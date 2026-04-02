/**
this tells ld how to set up the memory layout of the kernel
first it tells ld that the start location of the binary should be the symbol "start"
then tells that the .text (where the code goes) section should start at 0x100000
then it says that the .data (initialized static data) and the .bss (uninitialized static data) sections should start at the next page boundary
we put the .rodata (read-only data) section in the same place as the .data section because it's part of the same "region"
then it says that the end of the kernel should be the symbol "end"
BLOCK(4K) ensure that the section starts on a 4KB boundary
ALIGN(4K) ensure that the section is aligned to a 4KB boundary
**/

/* tells ld to output an elf32-i386 file */
OUTPUT_FORMAT("elf32-i386") 
/* tells ld to output an i386 file */
OUTPUT_ARCH(i386)
/* tells ld to start execution at the symbol "_start" */
ENTRY(_start)

/* PT_LOAD (1)
Indicates that this program header describes a segment to be loaded from the
file. */

PHDRS
{
    /* flags bits: 0 = execute, 1 = write, 2 = read */
	gdt_segment  	PT_LOAD FLAGS((1 << 2)); /* 4 = Read only */
}

SECTIONS
{
	. = 0x00000800;
	.gdt :
	{
		KEEP(*(.gdt))
	} :gdt_segment

	. = 0x1000;

	.text (ALIGN(4K)):
	{
		*(.multiboot)
		*(.text)
	}

	.rodata (ALIGN(4K)):
	{
		*(.rodata)
	}

	.data (ALIGN(4K)):
	{
		*(.data)
	}

	.bss (ALIGN(4K)):
	{
		*(COMMON)
		*(.bss)
	}
}