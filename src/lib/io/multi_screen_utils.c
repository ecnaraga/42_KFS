#include "../lib.h"

extern uint8_t terminal_color;
extern size_t terminal_row[3];
extern size_t terminal_column[3];
extern uint16_t *terminal_buffer;
extern uint16_t terminal_screen[3][2000];
extern uint8_t i_screen;
extern const size_t MAX_INDEX;

void	screen_newline(uint8_t screen) {
	while (terminal_column[screen] < VGA_WIDTH - 1)
		screen_putstr(" ", screen);
	screen_putstr(" ", screen);
}

/*
To handle \r
*/
void	screen_carriage_return(uint8_t screen) {
	terminal_column[screen] = 0;
}

/*
To handle \r
*/
void	screen_vert_tab(uint8_t screen) {
	size_t tmp = terminal_column[screen];
	screen_newline(screen);
	terminal_column[screen] = tmp - 1;
	set_cursor(terminal_row[screen] * VGA_WIDTH + terminal_column[screen] - 1);
}

/*
Erase the previous char on the same row
*/
void    screen_backspace(uint8_t screen) {
    if (terminal_column[screen] == 0)
		return;
	terminal_column[screen]--;
	screen_putchar(' ', screen);
	terminal_column[screen]--;
	set_cursor(terminal_row[screen] * VGA_WIDTH + terminal_column[screen] - 1);
}

int	screen_isspace(char c, uint8_t screen) {
	if (c == '\n')
        return(screen_newline(screen), 1);
	if (c == '\r')
        return(screen_carriage_return(screen), 1);
	if (c == '\b')
        return(screen_backspace(screen), 1);
	if (c == '\t')
		return(screen_putstr("    ", screen));
	if (c == '\v')
		return(screen_vert_tab(screen), 1);
	if (c == '\f' || c == '\a')
		return(1);
	return (0);
}

void	ft_inc_colrow_screen(uint8_t screen) {
	if (terminal_column[screen] < VGA_WIDTH - 1)
		terminal_column[screen]++;
	else if (terminal_row[screen] < VGA_HEIGHT - 1) {
		terminal_row[screen]++;
		terminal_column[screen] = 0;
	}
	else {
		for (size_t i = 0 ; i <= MAX_INDEX - VGA_WIDTH ; i++)
		terminal_screen[screen][i] = terminal_screen[screen][i + VGA_WIDTH];
		for (size_t i = MAX_INDEX - VGA_WIDTH + 1; i <= MAX_INDEX ; i++)
		terminal_screen[screen][i] = vga_entry(' ', terminal_color);
		terminal_column[screen] = 0;
	}
}

/*
Write a char on the current position of a screen
*/
int	screen_putchar(char c, uint8_t screen) {
	
	if (c) {
		size_t index = terminal_row[screen] * VGA_WIDTH + terminal_column[screen];

		if (c >= '\a' && c <= '\r')
			return (screen_isspace(c, screen));
		terminal_screen[screen][index] = vga_entry(c, terminal_color);
		ft_inc_colrow_screen(screen);
		return (1);
	}
	return (0);
}

/*
Write a str on the current position on the screen corresponding
*/
int	screen_putstr(char *s, uint8_t screen) {
	
	size_t i = 0;
    size_t len = strlen(s);
	
	while (i < len) {
        screen_putchar(s[i], screen);
		i++;
	}
	return (len);
}

/*
To switch Terminal screen : Short cut = CTRL + SPACE
*/
void	terminal_screen_switch() {
	i_screen = (i_screen < 2) * (i_screen + 1);
	for (size_t i = 0; i < MAX_INDEX; i++) {
		terminal_buffer[i] = terminal_screen[i_screen][i];
	}
	set_cursor(terminal_row[i_screen] * VGA_WIDTH + terminal_column[i_screen] - 1);
}