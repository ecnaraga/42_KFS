#include "shell.h"
extern size_t terminal_row[3];
extern size_t terminal_column[3];
extern uint16_t *terminal_buffer;
extern uint8_t i_screen;

/*
Return the offset where begin the command line
*/
uint16_t    ft_find_prompt(uint16_t offset) {
    uint16_t *tmp = terminal_buffer + offset;
    char prompt[5];
    memset(prompt, 0, 5);
    for (int i = 0; i < 5; i++)
        prompt[i] = tmp[i] & 0xFF;
    if (!strncmp("kfs$ ", prompt, 5))
        return (offset + 5);
    else
       return (ft_find_prompt(offset - VGA_WIDTH));
}

int    look_cmd(char *command_line) {

    if (!strncmp(command_line, "print_kernel_stack", 18))
        return (print_kernel_stack(command_line + 18));
    if (!strcmp(command_line, "available_stack"))
        return (available_stack(), 0);
    if (!strcmp(command_line, "used_stack"))
        return (used_stack(), 0);
    if (!strcmp(command_line, "reboot"))
        return (reboot(), 0);
    else
        return (printk("\nError : command not found\n"), 127);
}

int    ft_command_line(void) {

    uint16_t command_begin  = ft_find_prompt((terminal_row[i_screen]) * VGA_WIDTH);
    uint16_t command_end = terminal_row[i_screen] * VGA_WIDTH + terminal_column[i_screen];

    char command_line[2000];
    memset(command_line, 0, 2000);
    uint16_t *tmp = terminal_buffer + command_begin;
    for (int i = 0; i < command_end - command_begin; i++)
        command_line[i] = tmp[i] & 0xFF;
    return (look_cmd(command_line));
}
        
void   minishell(void) {
    ft_command_line();
    ft_prompt(SCREEN_PROMPT);
}