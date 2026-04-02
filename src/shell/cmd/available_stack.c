# include "../shell.h"

/* +0x10 allow to adjust size of used stack before that function is called */
void    available_stack() {
    register void* esp asm ("esp");
    printk("\nTotal stack available = %d bytes\n", (uint32_t)esp + 0x10 - (uint32_t)STACK_START);
}