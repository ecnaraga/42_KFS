#ifndef LIB_H
# define LIB_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../instr/asm.h"
#include "io/keyboard.h"

# define PORT_COM1 0x3F8

# define VGA_WIDTH 80
# define VGA_HEIGHT 25

# define VGA_COMMAND_REGISTER 0x3d4
# define VGA_DATA_REGISTER 0x3d5

/* VGA colors */
enum vga_color {
	VGA_COLOR_BLACK,
	VGA_COLOR_BLUE,
	VGA_COLOR_GREEN,
	VGA_COLOR_CYAN,
	VGA_COLOR_RED,
	VGA_COLOR_MAGENTA,
	VGA_COLOR_BROWN,
	VGA_COLOR_LIGHT_GREY,
	VGA_COLOR_DARK_GREY,
	VGA_COLOR_LIGHT_BLUE,
	VGA_COLOR_LIGHT_GREEN,
	VGA_COLOR_LIGHT_CYAN,
	VGA_COLOR_LIGHT_RED,
	VGA_COLOR_LIGHT_MAGENTA,
	VGA_COLOR_LIGHT_BROWN,
	VGA_COLOR_WHITE,
};

// Strings
int strlen(const char *str);
int strcmp(const char *str1, const char *str2);
char *strcat(char *dest, const char *src);
char *strcpy(char *dest, const char *src);
char *strncpy(char *dest, const char *src, int n);
char *strncat(char *dest, const char *src, int n);
int strncmp(const char *str1, const char *str2, int n);
char *strstr(const char *str, const char *substr);
char *strtok(char *str, const char *delim);
const char *reverse(char *str);

// VGA
void setcolor(uint8_t color);
uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg);
uint16_t vga_entry(unsigned char uc, uint8_t color);
void set_cursor(int index);
void    terminal_backspace();
int	screen_putchar(char c, uint8_t screen);
void	terminal_screen_switch();
int	screen_putstr(char *s, uint8_t screen);
void 	terminal_arrow_left();
void 	terminal_arrow_right();

// IO
void putcharat(char c, uint8_t color, size_t x, size_t y);
void putchar(char c);
void puts(const char *data);
void puts_with_serial(const char *data);
int printk(const char *fmt, ...);

// Serial
void log_to_serial(char c);
void log_to_serial_str(const char *str);

// Number
uint32_t	ft_atoi_base_uintptr(char *str, uint8_t *err, uint16_t *i);
uint16_t	ft_atoi_uint16(char *str, uint8_t *err);
const char *itoa(int value, char *str, int base);
const char *uitoa(unsigned int value, char *str, int base);

// Memory
void	*memset(void *s, int c, size_t n);

// Test
int	ft_isuppcase(int c);
int	ft_islowcase(int c);


#endif
