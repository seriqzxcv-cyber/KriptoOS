/* 
 * TouraXP Kernel - Main Entry Point
 * A minimal kernel with Windows XP-style boot sequence
 */

#include "include/types.h"
#include "include/io.h"

// Simple boot logo resembling XP style
void draw_boot_screen() {
    clear_screen();
    print_string("Toura XP");
    print_string("Version 1.0 (Build 2600)");
    print_string("Copyright (c) Toura Corporation");
    print_string("");
    print_string("Loading kernel... ");
}

void kernel_main() {
    draw_boot_screen();
    
    // Simulate loading phases
    sleep_ms(500);
    print_string("[OK]");
    newline();
    
    print_string("Initializing hardware... ");
    sleep_ms(800);
    print_string("[OK]");
    newline();
    
    print_string("Loading drivers... ");
    sleep_ms(1000);
    print_string("[OK]");
    newline();
    
    print_string("Starting system services... ");
    sleep_ms(1200);
    print_string("[OK]");
    newline();
    
    print_string("");
    print_string("Welcome to Toura XP!");
    print_string("System ready.");
    
    // Halt or enter shell loop
    while(1) {
        // Idle loop
    }
}
