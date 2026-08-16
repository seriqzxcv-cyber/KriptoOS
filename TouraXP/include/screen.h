#ifndef SCREEN_H
#define SCREEN_H

#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

// XP Colors: Blue background, White text
#define XP_BLUE 0x1
#define XP_WHITE 0xF
#define XP_COLOR (XP_BLUE << 4 | XP_WHITE)

void screen_clear();
void screen_print(const char* str);
void screen_print_at(const char* str, int x, int y);
void screen_set_cursor(int x, int y);

#endif
