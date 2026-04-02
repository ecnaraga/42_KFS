#ifndef GDT_H
#define GDT_H

#include <stdint.h>

#define GDT_ENTRY_COUNT 7

typedef struct gdt_entry {
	uint16_t limit_low; // lower 16bit of the limit
	uint16_t base_low; // lower 16bit of the base
	uint8_t base_middle; // next 8bit of the base
	uint8_t access; // access flags
	uint8_t granularity; // granularity
	uint8_t base_high; // last 8bits of the base
} __attribute__((packed)) t_gdt_entry;

typedef struct gdt_ptr {
	uint16_t len; // size of the GDT - 1
	uint32_t ptr;
} __attribute__((packed)) t_gdt_ptr;

void init_gdt(void);

#endif
