/*
 * SHADOW OS TIMER IMPLEMENTATION
 * ==============================
 * Manages system timing using PIT
 */

#include "timer.h"
#include "pic.h"
#include "idt.h"

// Global tick counter
static volatile uint64_t timer_ticks = 0;

/*
 * Timer interrupt handler
 * SIMPLE: This is called every time the timer ticks
 */
static void timer_handler(void) {
    timer_ticks++;
    pic_send_eoi(0);  // Send EOI to PIC for IRQ 0
}

/*
 * Initialize timer
 * SIMPLE: Set up the metronome to tick at desired frequency
 */
void timer_init(uint32_t frequency) {
    // Register timer interrupt handler
    register_interrupt_handler(32, timer_handler);  // IRQ 0 = INT 32
    
    // Calculate divisor for desired frequency
    uint32_t divisor = PIT_FREQUENCY / frequency;
    
    // Send command byte (channel 0, lobyte/hibyte, rate generator mode)
    outb(PIT_COMMAND, 0x36);
    
    // Send divisor
    outb(PIT_CHANNEL0, divisor & 0xFF);         // Low byte
    outb(PIT_CHANNEL0, (divisor >> 8) & 0xFF);  // High byte
    
    // Unmask timer IRQ
    pic_unmask_irq(0);
}

/*
 * Get current tick count
 * SIMPLE: How many times has the timer ticked since boot?
 */
uint64_t timer_get_ticks(void) {
    return timer_ticks;
}

/*
 * Wait for specified number of ticks
 * SIMPLE: Busy-wait (not ideal but simple)
 */
void timer_wait(uint32_t ticks) {
    uint64_t end_tick = timer_ticks + ticks;
    while (timer_ticks < end_tick) {
        __asm__ volatile("hlt");  // Halt until interrupt
    }
}
