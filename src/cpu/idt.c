#include "idt.h"
#include "../instr/asm.h"
#include "../lib/lib.h"

__attribute__((aligned(0x10))) struct idt_gate_descriptor idt[256];

/*
Offset : address of the function that will be called for this interrupt
Selector : code segment adress initialized in GDT 
*/
struct idt_gate_descriptor set_idt_descriptor(uint32_t offset,
					      uint16_t selector, uint8_t access)
{
	struct idt_gate_descriptor gate;

	gate.offset_low = offset & 0xFFFF;
	gate.offset_high = (offset >> 16) & 0xFFFF;
	gate.segment_selector = selector;
	gate.reserved = 0x0;
	gate.access = access;
	return (gate);
}

void io_wait(void)
{
	outb(0x80, 0);
}

/*
Initialisation of a PIC 8259 requires 4 steps (ICW = Initialization Command Words):
// Step ICW1
    ICW1 : Begin initialisation (0x10) and notice if ICW4 is used (+ 0x01 if used).
    ICW2 : Define the new offset of the PIC chips into the IDT
        => redifines the IDT's index that are gonna be used for the IRQ's(entries) PIC chips
    ICW3 : Set up cascade mode(if a PIC slave is present).
    ICW4 : Define the PIC's mode (8086/8080, EOI automatique, etc.).
*/
void remap_pic()
{
	// Step ICW1
	outb(PIC1_CMD, ICW1_INIT | ICW1_ICW4);
	io_wait();
	outb(PIC2_CMD, ICW1_INIT | ICW1_ICW4);
	io_wait();
	// Step ICW2 => Re map PIC chips after CPU exception (going from offset (index) 0x0 to 0x1F) to avoid conflicts
	outb(PIC1_DATA,
	     0x20); // Interrupt number (index in IDT) 0x20 to 0x27 reserved for Master PIC
	io_wait();
	outb(PIC2_DATA,
	     0x28); // Interrupt number (index in IDT) 0x28 to 0x2F reserved for Master PIC
	io_wait();
	// Step ICW3
	outb(PIC1_DATA,
	     0b00000100); // Set up IRQ2 corresponding bit in PIC master to 1 to tell there is a PIC Slave
	io_wait();
	outb(PIC2_DATA,
	     0b00000010); // Set up IRQ9 corresponding bit in PIC slave to 1 to tell it's cascade identity
	io_wait();
	// Step ICW4 : Activate the mode 8086 on the PIC chips to use Intel 8086 model for interruptions base of x86 architecture
	outb(PIC1_DATA, ICW4_8086);
	io_wait();
	outb(PIC2_DATA, ICW4_8086);
	io_wait();
	// END OF INITIALISATION
	outb(PIC1_DATA, 0);
	io_wait();
	outb(PIC2_DATA, 0);
	io_wait();
}

void isr_handler(struct InterruptRegisters *regs)
{
	if (regs->int_no < 32) {
		printk("ISR handler\n");
		for (;;)
			;
	}
}

/*
Pointer's function array that will contains the routines to handle IRQ (Interrupt request)
IRQ |           	Description
-------------------------------------------------------------
  0	| Programmable Interrupt Timer Interrupt
  1	| Keyboard Interrupt
  2	| Cascade (used internally by the two PICs. never raised)
  3	| COM2 (if enabled)
  4	| COM1 (if enabled)
  5	| LPT2 (if enabled)
  6	| Floppy Disk
  7	| LPT1 / Unreliable "spurious" interrupt (usually)
  8	| CMOS real-time clock (if enabled)
  9	| Free for peripherals / legacy SCSI / NIC
 10	| Free for peripherals / SCSI / NIC
 11	| Free for peripherals / SCSI / NIC
 12	| PS2 Mouse
 13	| FPU / Coprocessor / Inter-processor
 14	| Primary ATA Hard Disk
 15	| Secondary ATA Hard Disk 
*/
void *irq_routines[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

void irq_install_handler(uint8_t irq, void (*f)())
{
	irq_routines[irq] = f;
}

void irq_uninstall_handler(uint8_t irq)
{
	irq_routines[irq] = 0;
}

void irq_handler(struct InterruptRegisters *regs)
{
	void (*f)(struct InterruptRegisters *regs) =
		irq_routines[regs->int_no - 32];
	if (f) {
		f(regs);
	}
	// Send a End of Interrupt to the chip(s) that send the IRQ to say it was handle and for PIC to send more IRQ
	if (regs->int_no > 39) {
		outb(PIC2_CMD, EOI);
		io_wait();
	}
	outb(PIC1_CMD, EOI);
	io_wait();
}

// Interrupts table contains 256 interrupts
void idt_init(void)
{
	struct idtr idtr;
	idtr.base = (uint32_t)&idt;
	idtr.size = sizeof(struct idt_gate_descriptor) * 256 - 1;
	memset(idt, 0, 256 * sizeof(struct idt_gate_descriptor));

	// Initialisation of the PIC (Programmable interrupt Controller) chips
	remap_pic();

	// Gate's setup:
	//  CPU exceptions
	idt[0x00] = set_idt_descriptor((uint32_t)isr0, 0x08,
				       0b10001110); // Division by Zero
	idt[0x01] = set_idt_descriptor((uint32_t)isr1, 0x08,
				       0b10001110); // Debugger
	idt[0x02] = set_idt_descriptor((uint32_t)isr2, 0x08, 0b10001110); // NMI
	idt[0x03] = set_idt_descriptor((uint32_t)isr3, 0x08,
				       0b10001110); // Breakpoint
	idt[0x04] = set_idt_descriptor((uint32_t)isr4, 0x08,
				       0b10001110); // Overflow
	idt[0x05] =
		set_idt_descriptor((uint32_t)isr5, 0x08, 0b10001110); // Bounds
	idt[0x06] = set_idt_descriptor((uint32_t)isr6, 0x08,
				       0b10001110); // Invalid Opcode
	idt[0x07] = set_idt_descriptor((uint32_t)isr7, 0x08,
				       0b10001110); // Coprocessor not available
	idt[0x08] = set_idt_descriptor((uint32_t)isr8, 0x08,
				       0b10001110); // Double fault
	idt[0x09] =
		set_idt_descriptor((uint32_t)isr9, 0x08,
				   0b10001110); // Coprocessor Segment Overrun
	idt[0x0A] =
		set_idt_descriptor((uint32_t)isr10, 0x08,
				   0b10001110); // Invalid Task State Segment
	idt[0x0B] = set_idt_descriptor((uint32_t)isr11, 0x08,
				       0b10001110); // Segment not present
	idt[0x0C] = set_idt_descriptor((uint32_t)isr12, 0x08,
				       0b10001110); // Stack Fault
	idt[0x0D] = set_idt_descriptor((uint32_t)isr13, 0x08,
				       0b10001110); // General protection fault
	idt[0x0E] = set_idt_descriptor((uint32_t)isr14, 0x08,
				       0b10001110); // Page fault
	idt[0x0F] = set_idt_descriptor((uint32_t)isr15, 0x08,
				       0b10001110); // reserved
	idt[0x10] = set_idt_descriptor((uint32_t)isr16, 0x08,
				       0b10001110); // Math fault
	idt[0x11] = set_idt_descriptor((uint32_t)isr17, 0x08,
				       0b10001110); // Alignement Check
	idt[0x12] = set_idt_descriptor((uint32_t)isr18, 0x08,
				       0b10001110); // Machine Check
	idt[0x13] =
		set_idt_descriptor((uint32_t)isr19, 0x08,
				   0b10001110); // SIMD Floating-Point Exception
	idt[0x14] = set_idt_descriptor((uint32_t)isr20, 0x08, 0b10001110);
	idt[0x15] = set_idt_descriptor((uint32_t)isr21, 0x08, 0b10001110);
	idt[0x16] = set_idt_descriptor((uint32_t)isr22, 0x08, 0b10001110);
	idt[0x17] = set_idt_descriptor((uint32_t)isr23, 0x08, 0b10001110);
	idt[0x18] = set_idt_descriptor((uint32_t)isr24, 0x08, 0b10001110);
	idt[0x19] = set_idt_descriptor((uint32_t)isr25, 0x08, 0b10001110);
	idt[0x1A] = set_idt_descriptor((uint32_t)isr26, 0x08, 0b10001110);
	idt[0x1B] = set_idt_descriptor((uint32_t)isr27, 0x08, 0b10001110);
	idt[0x1C] = set_idt_descriptor((uint32_t)isr28, 0x08, 0b10001110);
	idt[0x1D] = set_idt_descriptor((uint32_t)isr29, 0x08, 0b10001110);
	idt[0x1E] = set_idt_descriptor((uint32_t)isr30, 0x08, 0b10001110);
	idt[0x1F] = set_idt_descriptor((uint32_t)isr31, 0x08, 0b10001110);

	//  PIC chips Interrupts Request (IRQ)
	idt[0x20] = set_idt_descriptor((uint32_t)irq0, 0x08, 0b10001110);
	idt[0x21] = set_idt_descriptor((uint32_t)irq1, 0x08, 0b10001110);
	idt[0x22] = set_idt_descriptor((uint32_t)irq2, 0x08, 0b10001110);
	idt[0x23] = set_idt_descriptor((uint32_t)irq3, 0x08, 0b10001110);
	idt[0x24] = set_idt_descriptor((uint32_t)irq4, 0x08, 0b10001110);
	idt[0x25] = set_idt_descriptor((uint32_t)irq5, 0x08, 0b10001110);
	idt[0x26] = set_idt_descriptor((uint32_t)irq6, 0x08, 0b10001110);
	idt[0x27] = set_idt_descriptor((uint32_t)irq7, 0x08, 0b10001110);
	idt[0x28] = set_idt_descriptor((uint32_t)irq8, 0x08, 0b10001110);
	idt[0x29] = set_idt_descriptor((uint32_t)irq9, 0x08, 0b10001110);
	idt[0x2A] = set_idt_descriptor((uint32_t)irq10, 0x08, 0b10001110);
	idt[0x2B] = set_idt_descriptor((uint32_t)irq11, 0x08, 0b10001110);
	idt[0x2C] = set_idt_descriptor((uint32_t)irq12, 0x08, 0b10001110);
	idt[0x2D] = set_idt_descriptor((uint32_t)irq13, 0x08, 0b10001110);
	idt[0x2E] = set_idt_descriptor((uint32_t)irq14, 0x08, 0b10001110);
	idt[0x2F] = set_idt_descriptor((uint32_t)irq15, 0x08, 0b10001110);
	idt_set_location(&idtr);
	printk("kernel: IDT initialisation done\n");
}
