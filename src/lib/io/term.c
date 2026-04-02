#include "../lib.h"
#include <stddef.h>

size_t terminal_row[3] = { 0, 0, 0 };
size_t terminal_column[3] = { 0, 0, 0 };
int move_cursor[3] = { 0, 0, 0 };
uint8_t terminal_color;
uint16_t *terminal_buffer;
extern uint16_t terminal_screen[3][2000];
extern uint8_t i_screen;
extern const size_t MAX_INDEX;

/* To set the color */
uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg)
{
	return fg | bg << 4;
}

/* To associate a color to a char */
uint16_t vga_entry(unsigned char uc, uint8_t color)
{
	return (uint16_t)uc | (uint16_t)color << 8;
}

void set_cursor(int index)
{
	if ((size_t)index >= MAX_INDEX)
		index -= VGA_WIDTH;
	index += 1;
	outb(VGA_COMMAND_REGISTER,
	     0x0e); // Indicate to the VGA_REGISTER that we are sending the 8 higher bits of cursor position
	outb(VGA_DATA_REGISTER, (unsigned char)(index >> 8)); // Send the bits
	outb(VGA_COMMAND_REGISTER,
	     0x0f); // Indicate to the VGA_REGISTER that we are sending the 8 lower bits of cursor position
	outb(VGA_DATA_REGISTER, (unsigned char)(index & 0xff)); // Send the bits
}

void ft_inc_colrow(void)
{
	if (terminal_column[i_screen] < VGA_WIDTH - 1)
		terminal_column[i_screen]++;
	else if (terminal_row[i_screen] < VGA_HEIGHT - 1) {
		terminal_row[i_screen]++;
		terminal_column[i_screen] = 0;
	} else {
		for (size_t i = 0; i <= MAX_INDEX - VGA_WIDTH; i++) {
			terminal_buffer[i] = terminal_buffer[i + VGA_WIDTH];
			terminal_screen[i_screen][i] =
				terminal_screen[i_screen][i + VGA_WIDTH];
		}
		for (size_t i = MAX_INDEX - VGA_WIDTH + 1; i <= MAX_INDEX;
		     i++) {
			terminal_buffer[i] = vga_entry(' ', terminal_color);
			terminal_screen[i_screen][i] =
				vga_entry(' ', terminal_color);
		}
		terminal_column[i_screen] = 0;
	}
}

void terminal_newline()
{
	while (terminal_column[i_screen] < VGA_WIDTH - 1)
		putchar(' ');
	putchar(' ');
	move_cursor[i_screen] = 0;
}

static int strncmp_uint16(uint16_t *s1, const char *s2, size_t n)
{
	size_t i;

	i = 0;
	if (n == 0)
		return (0);
	while ((s1[i] != '\0' || ((char *)s2)[i] != '\0') &&
	       s1[i] == ((unsigned char *)s2)[i] && i + 1 < n) {
		i++;
	}
	if (i == n)
		return (0);
	else
		return (((unsigned char *)s1)[i] - ((unsigned char *)s2)[i]);
}

static uint16_t terminal_is_prompt(size_t index)
{
	return (strncmp_uint16(terminal_buffer + index, "kfs$ ", 5));
}

static uint8_t move_back(void)
{
	if (terminal_column[i_screen] > 0) {
		terminal_column[i_screen]--;
		return (1);
	} else if (terminal_row[i_screen] > 0) {
		terminal_row[i_screen]--;
		terminal_column[i_screen] = VGA_WIDTH - 1;
		return (1);
	}
	return (0);
}

static uint8_t move_forward(void)
{
	if (terminal_column[i_screen] < VGA_WIDTH - 1) {
		terminal_column[i_screen]++;
		return (1);
	} else if (terminal_row[i_screen] < VGA_HEIGHT - 1) {
		terminal_row[i_screen]++;
		terminal_column[i_screen] = 0;
		return (1);
	}
	return (0);
}

/*
Erase the previous char on the same row
*/
void terminal_backspace()
{
	if (terminal_column[i_screen] == 5 &&
	    terminal_is_prompt(terminal_row[i_screen] * VGA_WIDTH) ==
		    0) // Impossible to delete the prompt
		return;
	if (terminal_column[i_screen] > 0)
		terminal_column[i_screen]--;
	else if (terminal_row[i_screen] > 0) {
		terminal_row[i_screen]--;
		terminal_column[i_screen] = VGA_WIDTH - 1;
	} else
		return;
	putchar(' ');
	move_back();
	set_cursor(terminal_row[i_screen] * VGA_WIDTH +
		   terminal_column[i_screen] - 1);
}

void terminal_arrow_left()
{
	if (terminal_column[i_screen] == 5 &&
	    terminal_is_prompt(terminal_row[i_screen] * VGA_WIDTH) ==
		    0) // Impossible to delete the prompt
		return;
	if (!move_back())
		return;
	move_cursor[i_screen]++;
	set_cursor(terminal_row[i_screen] * VGA_WIDTH +
		   terminal_column[i_screen] - 1);
}

void terminal_arrow_right()
{
	if (move_cursor[i_screen] > 0) {
		move_cursor[i_screen]--;
		move_forward();
		set_cursor(terminal_row[i_screen] * VGA_WIDTH +
			   terminal_column[i_screen] - 1);
	}
}

void terminal_vert_tab()
{
	size_t tmp = terminal_column[i_screen];
	terminal_newline();
	terminal_column[i_screen] = tmp - 1;
	set_cursor(terminal_row[i_screen] * VGA_WIDTH +
		   terminal_column[i_screen] - 1);
}

void putcharat(char c, uint8_t color, size_t x, size_t y)
{
	const size_t index = y * VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
	terminal_screen[i_screen][index] = terminal_buffer[index];
	ft_inc_colrow();
	set_cursor(index);
}

void putchar(char c)
{
	switch (c) {
	case '\n':
		terminal_newline();
		break;
	case '\t':
		puts("    ");
		break;
	case '\r':
		terminal_column[i_screen] = 0;
		break;
	case '\b':
		terminal_backspace();
		break;
	case '\v':
		terminal_vert_tab();
		break;
	default:
		putcharat(c, terminal_color, terminal_column[i_screen],
			  terminal_row[i_screen]);
		break;
	}
}

void puts(const char *data)
{
	int len = strlen(data);
	for (int i = 0; i < len; i++)
		putchar(data[i]);
}

void puts_with_serial(const char *data)
{
	int len = strlen(data);
	for (int i = 0; i < len; i++)
		log_to_serial(data[i]);
	puts(data);
}
