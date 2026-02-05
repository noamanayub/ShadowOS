/*
 * SHADOW OS PIC IMPLEMENTATION
 * ============================
 * Initializes and manages the 8259 PIC chips
 */

#include "pic.h"

/*
 * Initialize PIC
 * SIMPLE: Tell the interrupt secretary how to organize interrupts
 */
void pic_init(void) {
    uint8_t mask1, mask2;
    
    // Save masks
    mask1 = inb(PIC1_DATA);
    mask2 = inb(PIC2_DATA);
    
    // Start initialization sequence
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();
    
    // Set vector offsets
    // Master PIC: IRQ 0-7 mapped to INT 32-39
    // Slave PIC: IRQ 8-15 mapped to INT 40-47
    outb(PIC1_DATA, 32);
    io_wait();
    outb(PIC2_DATA, 40);
    io_wait();
    
    // Tell PICs about their cascade connection
    outb(PIC1_DATA, 4);        // Slave on IRQ2
    io_wait();
    outb(PIC2_DATA, 2);        // Slave cascade identity
    io_wait();
    
    // Set 8086 mode
    outb(PIC1_DATA, ICW4_8086);
    io_wait();
    outb(PIC2_DATA, ICW4_8086);
    io_wait();
    
    // Restore masks
    outb(PIC1_DATA, mask1);
    outb(PIC2_DATA, mask2);
}

/*
 * Send End of Interrupt signal
 * SIMPLE: Tell PIC "I'm done handling this interrupt"
 */
void pic_send_eoi(uint8_t irq) {
    if (irq >= 8) {
        outb(PIC2_COMMAND, PIC_EOI);
    }
    outb(PIC1_COMMAND, PIC_EOI);
}

/*
 * Mask (disable) an IRQ
 * SIMPLE: Block interrupts from specific hardware
 */
void pic_mask_irq(uint8_t irq) {
    uint16_t port;
    uint8_t value;
    
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    
    value = inb(port) | (1 << irq);
    outb(port, value);
}

/*
 * Unmask (enable) an IRQ
 * SIMPLE: Allow interrupts from specific hardware
 */
void pic_unmask_irq(uint8_t irq) {
    uint16_t port;
    uint8_t value;
    
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    
    value = inb(port) & ~(1 << irq);
    outb(port, value);
}
