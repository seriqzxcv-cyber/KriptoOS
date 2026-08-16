/* Basic I/O functions for the kernel */
#ifndef _IO_H
#define _IO_H

#include "types.h"

// VGA Text mode constants
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

// Color codes (XP Blue theme style)
#define VGA_COLOR_BLUE 0x1
#define VGA_COLOR_WHITE 0xF
#define VGA_COLOR_LIGHT_BLUE 0x9

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline void clear_screen() {
    // In a real kernel, this would clear VGA memory
    // For now, it's a placeholder
}

static inline void print_string(const char* str) {
    // In a real kernel, this would write to VGA buffer
    // Placeholder implementation
    volatile char* ptr = (volatile char*)0xB8000;
    while (*str) {
        *ptr++ = *str++;
        *ptr++ = VGA_COLOR_WHITE;
    }
}

static inline void newline() {
    print_string("\n\r");
}

static inline void sleep_ms(uint32_t ms) {
    // Simple busy wait - in real kernel use PIT or ACPI
    volatile uint32_t i;
    volatile uint32_t j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 100000; j++) {
            __asm__ volatile ("nop");
        }
    }
}

#endif
