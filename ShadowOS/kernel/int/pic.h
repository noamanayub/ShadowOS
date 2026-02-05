/*
 * SHADOW OS PIC (PROGRAMMABLE INTERRUPT CONTROLLER)
 * =================================================
 * SIMPLE EXPLANATION: The PIC is like a secretary for hardware interrupts.
 * It receives interrupt signals from hardware (keyboard, timer, etc.) and
 * forwards them to the CPU in an organized way.
 */

#ifndef PIC_H
#define PIC_H

#include "../types.h"

// PIC I/O ports
#define PIC1_COMMAND    0x20
#define PIC1_DATA       0x21
#define PIC2_COMMAND    0xA0
#define PIC2_DATA       0xA1

// PIC commands
#define PIC_EOI         0x20    // End of interrupt
#define ICW1_ICW4       0x01    // ICW4 needed
#define ICW1_INIT       0x10    // Initialization
#define ICW4_8086       0x01    // 8086 mode

// Functions
void pic_init(void);
void pic_send_eoi(uint8_t irq);
void pic_mask_irq(uint8_t irq);
void pic_unmask_irq(uint8_t irq);

// Port I/O functions
static inline void outb(uint16_t port, uint8_t value) {
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void io_wait(void) {
    outb(0x80, 0);  // Write to unused port for short delay
}

#endif
