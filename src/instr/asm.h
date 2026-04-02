#ifndef ASM_HEADER_H
#define ASM_HEADER_H

#include <stdint.h>

static inline void outb(uint16_t port, uint8_t val)
{
	asm volatile("outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
}

static inline uint8_t inb(uint16_t port)
{
	uint8_t ret;
	asm volatile("inb %w1, %b0" : "=a"(ret) : "Nd"(port) : "memory");
	return ret;
}

void cli(void);
void hlt(void);
void pause(void);
void sti(void);

void lgdt(intptr_t addr);

int is_protected_mode(void);

#endif
