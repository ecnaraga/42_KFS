#include "shell.h"

extern uint8_t terminal_color;
extern size_t terminal_row[3];
extern size_t terminal_column[3];
extern uint8_t i_screen;

void    ft_prompt(uint8_t cmd) {
    terminal_color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
    if (cmd == TERM_INIT) {
        screen_putstr("kfs$ ", 1);
        screen_putstr("kfs$ ", 2);
    }
    printk("kfs$                                                                            ");
    terminal_row[i_screen] -= 1;
    terminal_column[i_screen] = 5;
    terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    set_cursor(terminal_row[i_screen] * VGA_WIDTH + terminal_column[i_screen] - 1);
}
