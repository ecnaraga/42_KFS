#ifndef SHELL_H
# define SHELL_H

#include "../lib/lib.h"

extern uint8_t stack_top;
extern uint8_t stack_bottom;

# define STACK_START ((uintptr_t)&stack_bottom)
# define STACK_END   ((uintptr_t)&stack_top)
# define STACK_SIZE  (STACK_END - STACK_START)

//Prompt
void    ft_prompt(uint8_t cmd);

// Shell
void   minishell(void);

// Command
int     print_kernel_stack(char *opt);
void    used_stack();
void    available_stack();
void    reboot();

#endif