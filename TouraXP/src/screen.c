#include "../include/screen.h"

static unsigned short* vga = (unsigned short*)VGA_MEMORY;
static int cursor_x = 0;
static int cursor_y = 0;

void screen_clear() {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i] = XP_COLOR | (' ' << 8);
    }
    cursor_x = 0;
    cursor_y = 0;
}

void screen_print_at(const char* str, int x, int y) {
    cursor_x = x;
    cursor_y = y;
    screen_print(str);
}

void screen_print(const char* str) {
    while (*str) {
        if (*str == '\n') {
            cursor_x = 0;
            cursor_y++;
        } else if (*str == '\r') {
            cursor_x = 0;
        } else {
            vga[cursor_y * VGA_WIDTH + cursor_x] = XP_COLOR | (*str << 8);
            cursor_x++;
            if (cursor_x >= VGA_WIDTH) {
                cursor_x = 0;
                cursor_y++;
            }
        }
        if (cursor_y >= VGA_HEIGHT) {
            // Scroll (simple implementation - just reset)
            cursor_y = 0;
        }
        str++;
    }
}

void screen_set_cursor(int x, int y) {
    cursor_x = x;
    cursor_y = y;
}
