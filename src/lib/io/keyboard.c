#include <stdint.h>
#include "keyboard.h"
#include "../lib.h"
#include "../../instr/asm.h"
#include "../../cpu/idt.h"
#include "../../cpu/timer.h"
#include "../../shell/shell.h"

uint8_t caps_lock = 0;
uint8_t shift_on = 0;
uint8_t nums_lock = 0;
uint8_t ctrl_on = 0;
uint8_t alt_on = 0;

char map_lowcase[84] = {
	0, 0,	   '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-',  '=',
	0, '	', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[',  ']',
	0, 0,	   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
	0, '\\',   'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,	   '*',
	0, ' ',	   0,	0,   0,	  0,   0,   0,	 0,   0,   0,	0,   0,	   0,
	0, 0,	   0,	0,   '-', 0,   0,   0,	 '+', 0,   0,	0,   0,	   0
};

char map_shiftcase[84] = {
	0, 0,	   '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+',
	0, '	', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}',
	0, 0,	   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
	0, '|',	   'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,	  '*',
	0, ' ',	   0,	0,   0,	  0,   0,   0,	 0,   0,   0,	0,   0,	  0,
	0, 0,	   0,	0,   '-', 0,   0,   0,	 '+', 0,   0,	0,   0,	  0
};

char map_numcase[13] = { '7', '8', '9', '-', '4', '5', '6',
			 '+', '1', '2', '3', '0', '.' };

/*
Define comportement when keyboard touch is press
Keyboard device is readable from port 0x60
*/
void keyboard_handler(struct InterruptRegisters *regs __attribute__((unused)))
{
	uint8_t data = inb(KEYBOARD_DATA);
	io_wait();

	switch (data) {
	case 0:
		break;
	case 1: // Escape
		break;
	case 14 : // BackSpace
		terminal_backspace();
		break;
	case 28 : // Enter
		minishell();
		break;
	case 29: // Key press ctrl pad
		ctrl_on += 1;
		break;
	case 157: // Key release ctrl pad
		ctrl_on -= 1;
		break;
	case 42: // Key press shift pad
	case 54:
		shift_on += 1;
		break;
	case 170: // Key release shift pad
	case 182:
		shift_on -= 1;
		break;
	case 56: // Key press alt pad
		alt_on += 1;
		break;
	case 184: // Key release alt pad
		alt_on -= 1;
		break;
	case 57 : // To switch Terminal screen : CTRL + Space
		if (ctrl_on)
			terminal_screen_switch();
		else
			putchar(' ');
		break;
	case 58: // Caps lock
		caps_lock ^=
			1; // ^ => Bitwise operator XOR : Si les deux bits sont differents, ils set le bit a 1, sinon 0
		break;
	case 197: // NUMlink
		nums_lock ^=
			1; // ^ => Bitwise operator XOR : Si les deux bits sont differents, ils set le bit a 1, sinon 0
		break;
	default:
		if (data >= 59 && data <= 70) // 59 a 68 => F1 a F10 ; 70 = ?
			break;
		else if (data >= 84 && data <= 86) // 84 a 86 ??
			break;
		else if (data == 87 || data == 88) // F11 et F12
			break;
		else if (data >= 70 && data <= 83) {
			if (nums_lock) {
				char c = map_numcase[data - 71];
				putchar(c);
			}
			else if (data == 75)
				terminal_arrow_left();
			else if (data == 77)
				terminal_arrow_right();
		}
		else if (data <= 0x80) {
			char c;
			if (shift_on) {
				c = map_shiftcase[data];
				if (caps_lock)
					c += ft_isuppcase(c);
			} else {
				c = map_lowcase[data];
				if (caps_lock)
					c -= ft_islowcase(c);
			}
			putchar(c);
		}
		break;
	}
}

/*
Define the function that will be called in case of keyboard interrupt (handle by IRQ 1 of PIC chips)
*/
void keyboard_init()
{
	// flush keyboard buffer (grub leave junk in the buffer if we use it in the os selection panel for example)
	unsigned char status;
	do {
		status = inb(KEYBOARD_CMD);
		if (status & 0x01) {
			inb(KEYBOARD_DATA);
			io_wait();
		}
	} while (status & 0x01);
	irq_install_handler(1, &keyboard_handler);
	printk("kernel: Keyboard initialisation done\n");
}

/*
When a key is pressed: 
1. Micro Controller 8042 send an IRQ1 to the PIC Chip (8259)
2. PIC Chip receive the IRQ1 and stop the CPU
3. The IDT launch the routine function of our kernel
4. The routine function read the KEYBORD_DATA port and handle the pressed key
*/