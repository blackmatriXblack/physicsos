#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdint.h>
#include <stddef.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define MAX_INPUT_LEN 256
#define MAX_HISTORY 20

enum vga_color {
    VGA_BLACK = 0, VGA_BLUE = 1, VGA_GREEN = 2, VGA_CYAN = 3,
    VGA_RED = 4, VGA_MAGENTA = 5, VGA_BROWN = 6, VGA_LIGHT_GREY = 7,
    VGA_DARK_GREY = 8, VGA_LIGHT_BLUE = 9, VGA_LIGHT_GREEN = 10,
    VGA_LIGHT_CYAN = 11, VGA_LIGHT_RED = 12, VGA_LIGHT_MAGENTA = 13,
    VGA_LIGHT_BROWN = 14, VGA_WHITE = 15,
};

void terminal_init(void);
void terminal_setcolor(uint8_t color);
void terminal_putchar(char c);
void terminal_write(const char *data, size_t size);
void terminal_writestring(const char *data);
void terminal_writeline(const char *data);
void terminal_clear(void);
void terminal_printf(const char *fmt, ...);
void terminal_scroll(void);
void terminal_draw_hline(uint8_t color);
void terminal_center(const char *str, uint8_t color);

/* Input */
char terminal_getchar(void);
int terminal_readline(char *buf, int maxlen);
int terminal_get_int(void);
double terminal_get_double(void);

#endif
