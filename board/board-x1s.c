#include <arm64.h>
#include <debug.h>
#include <exynos990.h>

void early_patches(void)
{
    // Disable download verification
    uint32_t addr = SEARCH_PATTERN(LK_START, LK_END, 0x340002A0, 0x52800060, 0xB0000534, 0x12800DD5);
    writel(0x14000015, addr);

    // Allow download even when OEM lock is enabled (1)
    addr = SEARCH_PATTERN(LK_START, LK_END, 0x34003580, 0xF0000501, 0xAA1303E0, 0x9108C021, 0x94017D30);
    NOP(addr);

    // Allow download even when OEM lock is enabled (2)
    addr = SEARCH_PATTERN(LK_START, LK_END, 0x340046A0, 0xAA1303E1, 0x52800020, 0x94000B19, 0x91296341);
    NOP(addr);

    // Allow download when KG State is Prenormal
    addr = SEARCH_PATTERN(LK_START, LK_END, 0x37F83E80, 0x52800000);
    NOP(addr);

    // Always allow OEM unlock
    addr = SEARCH_PATTERN(LK_START, LK_END, 0xA9BF7BFD, 0x52800000, 0x910003FD, 0x97FFEEBB, 0x7100041F);
    writel(0x52800020, addr);
    writel(0xD65F03C0, addr + 4);

    // Allow custom binaries to boot under prenormal KG state
    addr = SEARCH_PATTERN(LK_START, LK_END, 0x37F806E0, 0x52800000, 0x97FFF415, 0x350002E0);
    NOP(addr);
}

void stage1(void) {
    printf("Tansoku early init done for x1s\n");
}

void stage2(void) {
    lcd_print(55, 100, COL_WHITE, COL_BLACK, "TANSOKU - handoff to kernel.");
    decon_string_update();
}