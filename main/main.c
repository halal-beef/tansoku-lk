#include <generated/autoconf.h>

#include <arm64.h>
#include <board.h>

void platform_early_init(void) {
    ((void(*)(void))CONFIG_PLATFORM_EARLY_INIT_BASE)();
}

__attribute__((section(".text.main"))) void main(void) {
    // Tansoku early setup
    // Need to patch stuff here before MMU is enabled, otherwise it cries about writing to read-only memory.

    // Set up other payload stages.
    NOP(CONFIG_SBL_SHELL_CHECK_CALLER_BASE);
    NOP(CONFIG_EXCEPTION_LOOP_CHECK_BASE);
    BL(CONFIG_EXCEPTION_LOOP_CHECK_BASE + 4, (uint32_t)(uintptr_t)stage1);
    BL(CONFIG_HANDOFF_BASE, (uint32_t)(uintptr_t)stage2);

    early_patches();
    platform_early_init();
}