#include "../include/screen.h"

void delay(int iterations) {
    for (volatile int i = 0; i < iterations; i++);
}

void draw_xp_boot_screen() {
    screen_clear();
    
    // Draw XP-style blue background is already set by screen_clear()
    
    // Center title
    const char* title = "Toura XP";
    const char* version = "Professional Build 2600";
    const char* copyright = "(c) Copyright Toura Corporation. All rights reserved.";
    
    screen_print_at(title, 35, 10);
    screen_print_at(version, 32, 12);
    
    // Draw loading bar area
    screen_print_at("Loading...", 35, 16);
    
    // Simulate loading blocks
    int bar_x = 35;
    for (int i = 0; i < 10; i++) {
        char block[2] = {(char)(177), 0}; // ASCII block character
        screen_print_at(block, bar_x + i * 2, 17);
        delay(500000);
    }
    
    screen_print_at("\n\nSystem Ready.", 35, 19);
}

void kernel_main() {
    // Initialize screen with XP colors
    screen_clear();
    
    // Display XP-style boot screen
    draw_xp_boot_screen();
    
    // Keep system running
    while (1) {
        __asm__ volatile ("hlt");
    }
}
