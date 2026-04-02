#include "asm.h"

void cli(void)
{
	asm volatile("cli");
}

void hlt(void)
{
	asm volatile("hlt");
}

void pause(void)
{
	asm volatile("pause");
}

void lgdt(intptr_t addr)
{
	asm volatile("lgdt %0" : : "m"(addr));
}

void sti(void)
{
	asm volatile("sti");
}

/**
 * returns 1 if we are in protected mode, 0 if we are in real mode
 */
int is_protected_mode(void)
{
	uint32_t cr0_val;
	asm volatile("mov %%cr0, %0" : "=r"(cr0_val));
	return (cr0_val & 0x1) == 1;
}
