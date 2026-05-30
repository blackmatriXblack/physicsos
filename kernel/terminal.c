#include "terminal.h"
#include <stdarg.h>
#include <string.h>

static uint16_t *terminal_buffer;
static size_t terminal_row;
static size_t terminal_column;
static uint8_t terminal_color;
static char input_history[MAX_HISTORY][MAX_INPUT_LEN];
static int history_count = 0;

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | (uint16_t)color << 8;
}

void terminal_init(void) {
    terminal_buffer = (uint16_t*)0xB8000;
    terminal_row = 0;
    terminal_column = 0;
    terminal_color = vga_entry(VGA_LIGHT_GREY, VGA_BLACK);
    terminal_clear();
}

void terminal_setcolor(uint8_t color) {
    terminal_color = color;
}

void terminal_scroll(void) {
    for (size_t y = 0; y < VGA_HEIGHT - 1; y++)
        for (size_t x = 0; x < VGA_WIDTH; x++)
            terminal_buffer[y * VGA_WIDTH + x] = terminal_buffer[(y + 1) * VGA_WIDTH + x];
    for (size_t x = 0; x < VGA_WIDTH; x++)
        terminal_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', terminal_color);
    terminal_row = VGA_HEIGHT - 1;
    terminal_column = 0;
}

void terminal_putchar(char c) {
    if (c == '\n') {
        terminal_column = 0;
        terminal_row++;
    } else if (c == '\r') {
        terminal_column = 0;
        return;
    } else if (c == '\t') {
        terminal_column = (terminal_column + 4) & ~3;
        return;
    } else if (c == '\b') {
        if (terminal_column > 0) terminal_column--;
        terminal_buffer[terminal_row * VGA_WIDTH + terminal_column] = vga_entry(' ', terminal_color);
        return;
    } else {
        size_t index = terminal_row * VGA_WIDTH + terminal_column;
        terminal_buffer[index] = vga_entry((unsigned char)c, terminal_color);
        terminal_column++;
    }
    if (terminal_column >= VGA_WIDTH) { terminal_column = 0; terminal_row++; }
    if (terminal_row >= VGA_HEIGHT) terminal_scroll();
}

void terminal_writestring(const char *data) {
    while (*data) terminal_putchar(*data++);
}

void terminal_writeline(const char *data) {
    terminal_writestring(data);
    terminal_putchar('\n');
}

void terminal_write(const char *data, size_t size) {
    for (size_t i = 0; i < size; i++) terminal_putchar(data[i]);
}

void terminal_clear(void) {
    for (size_t y = 0; y < VGA_HEIGHT; y++)
        for (size_t x = 0; x < VGA_WIDTH; x++)
            terminal_buffer[y * VGA_WIDTH + x] = vga_entry(' ', terminal_color);
    terminal_row = 0;
    terminal_column = 0;
}

void terminal_draw_hline(uint8_t color) {
    uint8_t old = terminal_color;
    terminal_setcolor(color);
    for (int i = 0; i < VGA_WIDTH; i++) terminal_putchar('=');
    terminal_putchar('\n');
    terminal_setcolor(old);
}

void terminal_center(const char *str, uint8_t color) {
    uint8_t old = terminal_color;
    terminal_setcolor(color);
    int len = strlen(str);
    int pad = (VGA_WIDTH - len) / 2;
    for (int i = 0; i < pad; i++) terminal_putchar(' ');
    terminal_writestring(str);
    terminal_putchar('\n');
    terminal_setcolor(old);
}

static void print_unsigned(unsigned long long num, int base) {
    char buf[64]; int i = 0;
    char *digits = "0123456789ABCDEF";
    if (num == 0) { terminal_putchar('0'); return; }
    while (num > 0) { buf[i++] = digits[num % base]; num /= base; }
    while (i > 0) terminal_putchar(buf[--i]);
}

static void print_signed(long long num) {
    if (num < 0) { terminal_putchar('-'); num = -num; }
    print_unsigned(num, 10);
}

void terminal_printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    for (const char *p = fmt; *p; p++) {
        if (*p != '%') { terminal_putchar(*p); continue; }
        p++;
        switch (*p) {
            case 'd': { int val = va_arg(args, int); print_signed(val); break; }
            case 'u': { unsigned int val = va_arg(args, unsigned int); print_unsigned(val, 10); break; }
            case 'x': case 'X': { unsigned int val = va_arg(args, unsigned int); print_unsigned(val, 16); break; }
            case 's': { const char *str = va_arg(args, const char*); terminal_writestring(str); break; }
            case 'c': { int ch = va_arg(args, int); terminal_putchar(ch); break; }
            case 'l': {
                p++;
                if (*p == 'l') { p++;
                    if (*p == 'u') { unsigned long long val = va_arg(args, unsigned long long); print_unsigned(val, 10); }
                    else if (*p == 'd') { long long val = va_arg(args, long long); print_signed(val); }
                }
                break;
            }
            case 'f': case 'g': { (void)va_arg(args, double); terminal_writestring("<float>"); break; }
            case '%': terminal_putchar('%'); break;
            default: terminal_putchar('%'); terminal_putchar(*p); break;
        }
    }
    va_end(args);
}

/* Keyboard input */
static const unsigned char kbd_us[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0, 'a','s','d','f','g','h','j','k','l',';','\'','`',
    0, '\\','z','x','c','v','b','n','m',',','.','/',0,
    '*',0,' ',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'-',0,0,0,'+',
    0,0,0,0,0,0,0,0,0,0,0
};

static uint8_t shift_pressed = 0;

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

char terminal_getchar(void) {
    unsigned char scancode;
    while (1) {
        while ((inb(0x64) & 1) == 0);
        scancode = inb(0x60);
        if (scancode == 0x2A) { shift_pressed = 1; continue; }
        if (scancode == 0xAA) { shift_pressed = 0; continue; }
        if (scancode < 0x80) {
            char c = kbd_us[scancode];
            if (c >= 'a' && c <= 'z' && shift_pressed) c -= 32;
            return c;
        }
    }
}

int terminal_readline(char *buf, int maxlen) {
    int i = 0;
    while (1) {
        char c = terminal_getchar();
        if (c == '\n') {
            buf[i] = '\0';
            terminal_putchar('\n');
            break;
        } else if (c == '\b') {
            if (i > 0) { i--; terminal_putchar('\b'); }
        } else if (c >= ' ' && i < maxlen - 1) {
            buf[i++] = c;
            terminal_putchar(c);
        }
    }
    if (i > 0 && history_count < MAX_HISTORY)
        strcpy(input_history[history_count++ % MAX_HISTORY], buf);
    return i;
}

int terminal_get_int(void) {
    char buf[16];
    terminal_readline(buf, 16);
    int val = 0, sign = 1, i = 0;
    if (buf[0] == '-') { sign = -1; i = 1; }
    while (buf[i] >= '0' && buf[i] <= '9')
        val = val * 10 + (buf[i++] - '0');
    return val * sign;
}

double terminal_get_double(void) {
    char buf[32];
    terminal_readline(buf, 32);
    double val = 0.0, frac = 1.0;
    int sign = 1, i = 0, afterdot = 0;
    if (buf[0] == '-') { sign = -1; i = 1; }
    while (buf[i] >= '0' && buf[i] <= '9') { val = val * 10 + (buf[i++] - '0'); }
    if (buf[i] == '.') { i++; afterdot = 1; }
    while (buf[i] >= '0' && buf[i] <= '9') { frac *= 0.1; val += frac * (buf[i++] - '0'); }
    return val * sign;
}
