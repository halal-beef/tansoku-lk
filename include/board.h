#pragma once

// Done in early init
void early_patches(void);

// First thing to run in platform_init
void stage1(void);

// Just before kernel handoff
void stage2(void);