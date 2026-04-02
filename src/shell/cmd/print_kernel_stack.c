# include "../shell.h"

static int    cmp(char **s1, char *s2, int i) {
    if (!strncmp(*s1, s2, (size_t)i) && ((*s1)[i] == ' ' || (*s1)[i] == 0)) {
        (*s1) += i;
        return (1);
    }
    return (0);
}

static void print_kernel_stack_doc(void) {
    printk("\nUsage: print_kernel_stack -a [0x<Starting address in hex>] -n [Number of stack frames]\n");
    printk("Options:\n");
    printk("-a, --address      print stack trace from adress to esp\n");
    printk("-n, --number       to indicate how many stack frames to print\n");
}

static char *option_adress(char *opt, uintptr_t **ptr, uint8_t *option) {
    uint8_t err = 0;
    uint16_t i = 0;
    
    *option = 1;
    *ptr = (uintptr_t*)ft_atoi_base_uintptr(opt, &err, &i);
    if (err == 1)
        return (printk("\nprint_kernel_stack : Invalid option\n"), NULL);
    if ((uint32_t)(*ptr) < STACK_START || (uint32_t)(*ptr) > STACK_END || (uint32_t)(*ptr) % 4)
        return (printk("\nprint_kernel_stack : Invalid starting adress\n"), NULL);
    opt = opt + i;
    for (; *opt == ' '; opt++);
    return (opt);
}

static int  option_number(char *opt, uintptr_t **ptr, uint8_t *option, register void* esp) {
    uint8_t err = 0;
    uint16_t i = 0;
    uint32_t line = -1;
    
    *option = 1;
    line = ft_atoi_uint16(opt, &err);
    if (err == 0) {
        i = 0;
        uint16_t cs_value;
        asm volatile ("mov %%cs, %0" : "=r"(cs_value));
        printk("\nYou are in ring %d\n", cs_value & 0x3); // If ring 0 => Kernel stack / If ring 3 => User stack // 2 derniers bit du registre cs (Code Segment Register) indique le ring dans lequl on est
        printk("Address: Value\n");
        while ((uint32_t)(*ptr) >= (uint32_t)esp && i++ < line) {
            printk("0x%x: 0x%x", (uintptr_t)(*ptr), **ptr);
            if (**ptr >= STACK_START && **ptr <= STACK_END)
                printk(" => Potential EIP");
            printk("\n");
            (*ptr)--;
        }
        return (0);
    }
    else
        return (printk("\nprint_kernel_stack : Invalid option\n"), 127);
}

/* Print the stack frame from Stack top to esp
option [-h --help]
option [-a --address]
option [-n --number]
*/
int    print_kernel_stack(char *opt) {
    register void* esp asm ("esp");
    uintptr_t* ptr;
    uint8_t option = 0;

    if (opt && opt[0]) {
        if (opt[0] != ' ')
            return (printk("\nError : command not found\n"), 127);
        for (; *opt == ' '; opt++);
        if (opt[0]) {
            if (cmp(&opt, "-h", 2) || cmp(&opt, "--help", 6))
                return (print_kernel_stack_doc(), 0);
            if (cmp(&opt, "-a", 2) || cmp(&opt, "--address", 9)) {
                opt = option_adress(opt, &ptr, &option);
                if (!opt)
                    return(127);
            }
            else
                ptr = (uintptr_t*)&stack_top;
            
            if (cmp(&opt, "-n", 2) || cmp(&opt, "--number", 8))
                return (option_number(opt, &ptr, &option, esp));
            if (option == 0)
                return (printk("\nprint_kernel_stack : Invalid option\n"), 127);
        }
        else
            ptr = (uintptr_t*)&stack_top;
    }
    else
        ptr = (uintptr_t*)&stack_top;
    uint16_t cs_value;
    asm volatile ("mov %%cs, %0" : "=r"(cs_value));
    printk("\nYou are in ring %d\n", cs_value & 0x3); // If ring 0 => Kernel stack / If ring 3 => User stack // 2 derniers bit du registre cs (Code Segment Register) indique le ring dans lequl on est
    printk("Address: Value\n");
    while ((uint32_t)ptr >= (uint32_t)esp) {
        printk("0x%x: 0x%x", (uintptr_t)ptr, *ptr);
        if (*ptr >= STACK_START && *ptr <= STACK_END)
            printk(" => Potential RIP");
        printk("\n");
        ptr--;
    }
    return (0);
}
