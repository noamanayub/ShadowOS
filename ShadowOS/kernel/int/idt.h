/*
 * SHADOW OS INTERRUPT DESCRIPTOR TABLE (IDT)
 * ==========================================
 * SIMPLE EXPLANATION: The IDT is like a phone book for interrupts.
 * When hardware (keyboard, timer) or software needs attention, 
 * the CPU looks up the handler in this table and calls it.
 */

#ifndef IDT_H
#define IDT_H

#include "../types.h"

// IDT entry structure (16 bytes each in 64-bit mode)
typedef struct {
    uint16_t offset_low;       // Handler address bits 0-15
    uint16_t selector;         // Code segment selector
    uint8_t ist;              // Interrupt Stack Table offset
    uint8_t type_attr;        // Type and attributes
    uint16_t offset_mid;       // Handler address bits 16-31
    uint32_t offset_high;      // Handler address bits 32-63
    uint32_t zero;            // Reserved, must be zero
} __attribute__((packed)) idt_entry_t;

// IDT pointer structure
typedef struct {
    uint16_t limit;           // Size of IDT - 1
    uint64_t base;            // Address of IDT
} __attribute__((packed)) idt_ptr_t;

// Number of interrupt vectors
#define IDT_ENTRIES 256

// Interrupt handler type
typedef void (*interrupt_handler_t)(void);

// IDT functions
void idt_init(void);
void idt_set_gate(uint8_t num, uint64_t handler, uint16_t selector, uint8_t flags);
void idt_load(void);

// Register interrupt handler
void register_interrupt_handler(uint8_t num, interrupt_handler_t handler);

#endif
