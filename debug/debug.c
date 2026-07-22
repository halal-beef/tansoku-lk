#include <stdint.h>

#include <generated/autoconf.h>

// VA_ARGS is dead...

// Debug prints, routed to somewhere that is accessible via last_kmsg/kmsg (and uart???). Not visible to screen.
int printf(const char* fmt, ...) {
    int ret = ((int (*)(const char*))(CONFIG_PRINTF_BASE))(fmt);
    return ret;
}

// Writes to the screen, at the given coordinates, with the given foreground and background colors.
void lcd_print(uint32_t x, uint32_t y, uint32_t fg, uint32_t bg, const char *fmt, ...) {
    ((void (*)(uint32_t, uint32_t, uint32_t, uint32_t, const char *))CONFIG_LCD_PRINT_BASE)(x, y, fg, bg, fmt);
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