#include <debug.h>

void early_patches(void)
{
    // TBD.
}

void stage1(void) {
    printf("Tansoku early init done for x1s\n");
}

void stage2(void) {
    lcd_print(55, 100, COL_WHITE, COL_BLACK, "TANSOKU - handoff to kernel.");
    decon_string_update();
}