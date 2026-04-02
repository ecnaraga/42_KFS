#include "kernel.h"

extern size_t terminal_row[3];
extern size_t terminal_column[3];
extern uint8_t terminal_color;
extern uint16_t *terminal_buffer;
uint16_t terminal_screen[3][2000];
uint8_t i_screen;
const size_t MAX_INDEX = VGA_HEIGHT * VGA_WIDTH - 1;

void setup_terminal(void)
{
	i_screen = 0;
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	terminal_buffer = (uint16_t *)0xB8000;
	for (size_t i = 0; i <= MAX_INDEX; i++) {
		putchar(' ');
		screen_putchar(' ', 1);
		screen_putchar(' ', 2);
	}
	for (int i = 0; i < 3; i++) {
		terminal_column[i] = 0;
		terminal_row[i] = 0;
	}
	terminal_color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
	printk("##    ## ######## ########\n");
	printk("##   ##  ##       ##      \n");
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	printk("####     #####    ########\n");
	terminal_color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
	printk("##  ##   ##             ##\n");
	printk("##   ##  ##             ##\n");
	printk("##    ## ##       ########\n\n");
	for (int i = 1 ; i < 3; i++) {
		screen_putstr("##    ## ######## ########\n", i);
		screen_putstr("##   ##  ##       ##      \n", i);
		screen_putstr("##  ##   ##       ##      \n", i);
		terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
		screen_putstr("####     #####    ########\n", i);
		terminal_color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
		screen_putstr("##  ##   ##             ##\n", i);
		screen_putstr("##   ##  ##             ##\n", i);
		screen_putstr("##    ## ##       ########\n\n", i);
	}
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
}

/**
 * https://wiki.osdev.org/Serial_Ports#Initialization:
 */
static int init_serial(void)
{
	outb(PORT_COM1 + 1, 0x00);
	outb(PORT_COM1 + 3, 0x80);
	outb(PORT_COM1 + 0, 0x03);
	outb(PORT_COM1 + 1, 0x00);
	outb(PORT_COM1 + 3, 0x03);
	outb(PORT_COM1 + 2, 0xC7);
	outb(PORT_COM1 + 4, 0x0B);
	outb(PORT_COM1 + 4, 0x1E);
	outb(PORT_COM1 + 0, 0xAE);
	if (inb(PORT_COM1 + 0) != 0xAE) // Check if the serial port is working
		return 1;
	outb(PORT_COM1 + 4, 0x0F); // if serial working set to normal operation
	return 0;
}

uint32_t multiboot_data[32];

void main(void *mboot_ptr)
{
	setup_terminal();
	printk("kernel: we are in %s mode\n",
	       is_protected_mode() ? "protected" : "real");

	// serial
	if (init_serial()) {
		printk("kernel: Failed to initialize serial port\n");
		die();
	}

	// multiboot
	for (int i = 0; i < 32; i++) {
		multiboot_data[i] = ((uint32_t *)mboot_ptr)[i];
	}

	init_gdt();
	idt_init();
	timer_init();
	keyboard_init();
	printk("kernel: Enabling interrupts\n");
	sti();
	printk("kernel: Interrupts enabled\n");
	printk("42\n");
	ft_prompt(TERM_INIT);
	for (;;)
		;
}
