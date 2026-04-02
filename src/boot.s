BITS 32
BIT_ALIGN EQU 1<<0 ; 4 byte align      
MEMINFO EQU  1<<1 ; request memory info from boot loader
FLAGS EQU    BIT_ALIGN | MEMINFO ; this is the Multiboot 'flag' field 
MAGIC EQU    0x1BADB002 ; multiboot magic number
CHECKSUM EQU -(MAGIC + FLAGS) ;


section .multiboot ; multiboot v1
ALIGN 4
DD MAGIC
DD FLAGS
DD CHECKSUM

; stack setup for the initial thread
section .bss
extern stack_bottom
extern stack_top
ALIGN 16
stack_bottom:
RESB 16384 ; 16 KiB
stack_top:

section .text ; code
global _start
extern main
_start:
	mov esp, stack_top

	call main

	cli
HaltKernel:
	hlt
	jmp HaltKernel
