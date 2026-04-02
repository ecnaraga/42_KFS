#include "../lib.h"

int is_transmit_empty(void)
{
	return inb(PORT_COM1 + 5) & 0x20;
}

int is_receive_empty(void)
{
	return inb(PORT_COM1 + 5) & 0x01;
}

char read_serial(void)
{
	while (is_receive_empty() == 0)
		;
	return inb(PORT_COM1);
}

void log_to_serial(char c)
{
	while (is_transmit_empty() == 0)
		;
	outb(PORT_COM1, c);
}

void log_to_serial_str(const char *str)
{
	while (*str) {
		log_to_serial(*str);
		str++;
	}
}