# include "../shell.h"
# include "../../instr/asm.h"

static  uint8_t    check_active_bit(uint8_t flags, uint8_t bit_to_check) {
    if (flags & (1 << bit_to_check))
        return (1);
    return (0);
}

/* If GDT at adress 0x800 => Need Grub to work so use rule make to test it and not make kernel who skip GRUB */
void reboot() {
    // Disable all interrupts
    asm volatile ("cli");

    // Clear Keyboard buffers to make sure Reset will be executed
    while (1) {
        uint8_t flags = inb(KEYBOARD_CMD); // Empty user data buffer
        // Empty Keyboard data if something in it (bit 0 of flags set to 1)
        if (check_active_bit(flags, 0))
            inb(KEYBOARD_DATA);
        // If bit 1 of flags set to 0 , there is nothing more in user data buffer, it's all clean
        if (check_active_bit(flags, 1) == 0) 
            break; 
    }
    while (inb(KEYBOARD_CMD) & 0x02);
    
    // Send Reset cmd (0xFE) to controler 8042
    outb(KEYBOARD_CMD, 0xFE);
    
    // In case it didn't work, put CPU down :
    hlt(); // Even if interrupts disable, in a while loop in case of NMI (Non maskable interrupt)
}
