#pragma once
#include <stdint.h>

#define COL_WHITE 0xFFFFFFFF
#define COL_BLACK 0x00000000

int printf(const char* fmt, ...);
void lcd_print(uint32_t x, uint32_t y, uint32_t fg, uint32_t bg, const char *fmt, ...);
uint32_t get_line(void);
void reset_line(void);

void decon_string_update(void);