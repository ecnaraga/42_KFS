#ifndef IDT_H
# define IDT_H

#include <stdint.h>

// Master PIC chip's IO base adress (port)
#define PIC1_CMD 0x20
#define PIC1_DATA 0x21
// Slave PIC chip's IO base adress (port)
#define PIC2_CMD 0xA0
#define PIC2_DATA 0xA1

#define ICW1_INIT 0x10
#define ICW1_ICW4 0x01
#define ICW4_8086 0x01 /* */

#define EOI 0x20 // End of Interrupt

// Size 64 bits
struct idt_gate_descriptor {
    uint16_t    offset_low;
    uint16_t    segment_selector;
    uint8_t     reserved;
    uint8_t     access;
    uint16_t    offset_high;
}__attribute__((packed));

struct idtr {
    uint16_t    size; 
    uint32_t    base;
}__attribute__((packed));

/*
We need to declare it in that order beacause when isr_handler is called, the stack state will be :
    stack state : esp, cr2, ds, edi, esi, ebp, ebx, edx, ..., ss
esp = pointer to the structure
csm, eflags, useresp, ss are registers pushed automatically at the moment of the interrupt
*/
struct InterruptRegisters {
    uint32_t cr2;
    uint32_t ds;
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t int_no, err_code;
    uint32_t eip, csm/*Code Segment State*/, eflags/*Processor State register*/, useresp /*User Stack Pointer*/, ss /*Stack Segment*/;
};

void    idt_init(void);
void    isr_handler(struct InterruptRegisters* regs);
void    irq_install_handler(uint8_t irq, void (*f)());
void    irq_handler(struct InterruptRegisters* regs);
void    idt_set_location(struct idtr *idtr);    
void    io_wait(void);


extern void    isr0(void);
extern void    isr1(void);
extern void    isr2(void);
extern void    isr3(void);
extern void    isr4(void);
extern void    isr5(void);
extern void    isr6(void);
extern void    isr7(void);
extern void    isr8(void);
extern void    isr9(void);
extern void    isr10(void);
extern void    isr11(void);
extern void    isr12(void);
extern void    isr13(void);
extern void    isr14(void);
extern void    isr15(void);
extern void    isr16(void);
extern void    isr17(void);
extern void    isr18(void);
extern void    isr19(void);
extern void    isr20(void);
extern void    isr21(void);
extern void    isr22(void);
extern void    isr23(void);
extern void    isr24(void);
extern void    isr25(void);
extern void    isr26(void);
extern void    isr27(void);
extern void    isr28(void);
extern void    isr29(void);
extern void    isr30(void);
extern void    isr31(void);

extern void    irq0(void);
extern void    irq1(void);
extern void    irq2(void);
extern void    irq3(void);
extern void    irq4(void);
extern void    irq5(void);
extern void    irq6(void);
extern void    irq7(void);
extern void    irq8(void);
extern void    irq9(void);
extern void    irq10(void);
extern void    irq11(void);
extern void    irq12(void);
extern void    irq13(void);
extern void    irq14(void);
extern void    irq15(void);

#endif