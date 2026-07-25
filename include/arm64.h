#pragma once
#include <stdint.h>

#define NOP(addr)           (*(uint32_t *)(uintptr_t)(addr) = 0xD503201F)
#define BL(from, to)        (*(uint32_t *)(uintptr_t)(from) = (uint32_t)(0x94000000 | (((to) - (from)) >> 2) & 0x3FFFFFF))

#define writel(val, addr)   (*(volatile uint32_t *)(uintptr_t)(addr) = (val))
#define readl(addr)         (*(volatile uint32_t *)(uintptr_t)(addr))

// Thank you Roger for your mommy ortiz sequence
#define SEARCH_PATTERN(start_addr, end_addr, ...)                        \
    ({                                                                       \
        static uint32_t pattern[] = {__VA_ARGS__};                           \
        const uint32_t pattern_count = sizeof(pattern) / sizeof(pattern[0]); \
        uint32_t result = 0;                                                 \
                                                                             \
        uint32_t max_addr = end_addr - (pattern_count * 4);                  \
        for (uint32_t offset = start_addr; offset < max_addr; offset += 4) { \
            uint32_t first_val = *(volatile uint32_t*)(uintptr_t)offset;     \
            if (first_val != pattern[0]) continue;                           \
                                                                             \
            uint32_t i;                                                      \
            for (i = 1; i < pattern_count; i++) {                            \
                uint32_t check_addr = offset + (i * 4);                      \
                uint32_t value = *(volatile uint32_t*)(uintptr_t)check_addr; \
                                                                             \
                if (value != pattern[i]) break;                              \
            }                                                                \
                                                                             \
            if (i == pattern_count) {                                        \
                result = offset;                                             \
                break;                                                       \
            }                                                                \
        }                                                                    \
                                                                             \
        result;                                                              \
    })
