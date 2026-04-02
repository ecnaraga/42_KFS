# include "../shell.h"

/* -0x10 allow to adjust size of used stack before that function is called */
void    used_stack() {
    register void* esp asm ("esp");
    printk("\nTotal used stack = %d bytes\n", (uint32_t)STACK_END - (uint32_t)esp - 0x10);
}