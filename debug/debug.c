#include <stdint.h>

#include <generated/autoconf.h>

#define __STRINGIFY(x) #x
#define STRINGIFY(x) __STRINGIFY(x)

// Debug prints, routed to somewhere that is accessible via last_kmsg/kmsg (and uart???). Not visible to screen.
__attribute__((naked))
int printf(const char* fmt, ...) {
    __asm__ volatile(
        "ldr x16, =" STRINGIFY(CONFIG_PRINTF_BASE) "\n\t"
        "br x16\n\t"
    );
}

// Writes to the screen, at the given coordinates, with the given foreground and background colors.
__attribute__((naked))
void lcd_print(uint32_t x, uint32_t y, uint32_t fg, uint32_t bg, const char *fmt, ...) {
    __asm__ volatile(
        "ldr x16, =" STRINGIFY(CONFIG_LCD_PRINT_BASE) "\n\t"
        "br x16\n\t"
    );
}

uint32_t get_line(void) {
    return ((uint32_t (*)(void))CONFIG_GET_LINE_BASE)();
}

void reset_line(void) {
    ((void (*)(void))CONFIG_RESET_LINE_BASE)();
}

// Tells DECON to update the screen.
void decon_string_update(void) {
    ((void (*)(void))CONFIG_DECON_STRING_UPDATE_BASE)();
}
