#include "gdt.h"
#include "../instr/asm.h"
#include "../kernel.h"

/**
 * memory segment:
 * GDT (Global Descriptor Table)
 * a descriptor is an entry in the GDT
 * a selector is a byte offset into the GDT (refers to a descriptor)
 * a segment: the region of memory described by the base address and limit of a
 * descriptor. a segment register: where the currently in use segments are
 * stored. segments registers are for kfs2 (not all of them): cs: code segment
 * register ds: data segment register ss: stack segment register es: extra
 * segment register fs: general-purpose segment register gs: general-purpose
 * segment register
 * ----
 * in other words, a GDT entry is a keycard, and a segment register is a locker.
 * we use a flat memory model (we can access all 4GB of memory.)
 * each GDT entry tells the CPU:
 * - what kind of memory it is (code, data or stack)
 * - Is it writable? executable? readable?
 * who can access it? (DPL: Descriptor Privilege Level)
 * - kernel(ring0) ? user(ring3) ?
 * where does the memory start(base address) and end(limit)?
 * we have 7 GDT entries:
 * 0: null descriptor
 * 1: kernel code segment descriptor
 * 2: kernel data segment descriptor
 * 3: kernel stack segment descriptor
 * 4: user code segment descriptor
 * 5: user data segment descriptor
 * 6: user stack segment descriptor
 * 7: tss descriptor (task state segment)
 */

struct gdt_entry gdt_entries[GDT_ENTRY_COUNT]
	__attribute__((section(".gdt"), aligned(16)));
struct gdt_ptr gdt_ptr;

void gdt_init_entry(int32_t num, uint32_t base, uint32_t limit, uint8_t access,
		    uint8_t granularity)
{
	if (num >= GDT_ENTRY_COUNT) {
		printk("kernel: GDT entry index out of bounds\n");
		die();
	}
	gdt_entries[num].base_low = (base & 0xFFFF);
	gdt_entries[num].base_middle = (base >> 16) & 0xFF;
	gdt_entries[num].base_high = (base >> 24) & 0xFF;
	gdt_entries[num].limit_low = (limit & 0xFFFF);
	gdt_entries[num].granularity = ((limit >> 16) & 0x0F);
	gdt_entries[num].granularity |= (granularity & 0xF0);
	gdt_entries[num].access = access;
}

void gdt_flush(void)
{
	asm volatile("cli");
	asm volatile("lgdt %0" : : "m"(gdt_ptr));
	asm volatile("mov $0x10, %ax");
	asm volatile("mov %ax, %ds");
	asm volatile("mov %ax, %es");
	asm volatile("mov %ax, %fs");
	asm volatile("mov %ax, %gs");
	asm volatile("mov %ax, %ss");
	asm volatile("ljmp $0x08, $next");
	asm volatile("next:");
}

void init_gdt(void)
{
	gdt_ptr.len = (sizeof(struct gdt_entry) * GDT_ENTRY_COUNT) - 1;
	gdt_ptr.ptr = (uintptr_t)&gdt_entries;

	gdt_init_entry(0, 0, 0, 0, 0); // null descriptor
	gdt_init_entry(1, 0, 0xFFFFFFFF, 0x9A,
		       0xCF); // kernel code segment descriptor
	gdt_init_entry(2, 0, 0xFFFFFFFF, 0x92,
		       0xCF); // kernel data segment descriptor
	gdt_init_entry(3, 0, 0xFFFFFFFF, 0x96,
		       0xCF); // kernel stack segment descriptor
	gdt_init_entry(4, 0, 0xFFFFFFFF, 0xFA,
		       0xCF); // user code segment descriptor
	gdt_init_entry(5, 0, 0xFFFFFFFF, 0xF2,
		       0xCF); // user data segment descriptor
	gdt_init_entry(6, 0, 0xFFFFFFFF, 0xF6,
		       0xCF); // user stack segment descriptor

	printk("kernel: GDT entries set, loading GDT pointer at 0x%x with length %d\n",
	       gdt_ptr.ptr, gdt_ptr.len);
	printk("kernel: Reloading segment registers\n");
	gdt_flush();
	printk("kernel: Segment registers reloaded\n");
}
