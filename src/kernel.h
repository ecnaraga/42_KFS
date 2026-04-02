#ifndef KERNEL_H
#define KERNEL_H

#include "lib/lib.h"
#include "cpu/gdt.h"
#include "cpu/idt.h"
#include "cpu/timer.h"
#include "shell/shell.h"

void setup_terminal(void);
void die(void);

#endif
