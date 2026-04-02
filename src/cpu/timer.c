#include <stdint.h>
#include "idt.h"
#include "../instr/asm.h"
#include "../lib/lib.h"

uint64_t    ticks;

void    timer_handle(struct InterruptRegisters *reg __attribute__((unused))) {
    ticks += 1;
}

/*
Define the function that will be called in case of timer interrupt (handle by IRQ 0 of PIC chips)
Port 0x43 : Mode/Command register (write only, a read is ignored) to set up PIT chip as:
    Bits        | Usage
    --------------------------------------------------------------------------
    7 and 6     | Select channel :
                |    0 0 = Channel 0
                |    0 1 = Channel 1
                |    1 0 = Channel 2
                |    1 1 = Read-back command (8254 only)
    5 and 4     | Access mode :
                |    0 0 = Latch count value command
                |    0 1 = Access mode: lobyte only
                |    1 0 = Access mode: hibyte only
                |    1 1 = Access mode: lobyte/hibyte
    3 to 1      | Operating mode :
                |    0 0 0 = Mode 0 (interrupt on terminal count)
                |    0 0 1 = Mode 1 (hardware re-triggerable one-shot)
                |    0 1 0 = Mode 2 (rate generator)
                |    0 1 1 = Mode 3 (square wave generator)
                |    1 0 0 = Mode 4 (software triggered strobe)
                |    1 0 1 = Mode 5 (hardware triggered strobe)
                |    1 1 0 = Mode 2 (rate generator, same as 010b)
                |    1 1 1 = Mode 3 (square wave generator, same as 011b)
    0           | BCD/Binary mode: 0 = 16-bit binary, 1 = four-digit BCD
Port 0x40 : Channel 0 data port (read/write)
*/
void    timer_init(void) {
    ticks = 0;
    irq_install_handler(0, timer_handle);

    uint32_t divisor = 1193180 / 100; // The oscillator used by the PIT chip runs at (roughly) 1.193182 MHz.
    outb(0x43, 0b00110110); // 0b00110110 = Channel 0 (It is the one that genarate an IRQ0), lobyte/hibyte, Mode 3, 16-bit binary
    outb(0x40, (uint8_t)(divisor & 0xFF)); // Send the 16 lowerbytes of the divisor to channel 0
    outb(0x40, (uint8_t)((divisor >> 8) & 0xFF));  // Send the 16 higherbytes of the divisor to channel 0
    printk("kernel: Timer initialisation done\n");
}