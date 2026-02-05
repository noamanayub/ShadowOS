/*
 * SHADOW OS PIT (PROGRAMMABLE INTERVAL TIMER)
 * ===========================================
 * SIMPLE EXPLANATION: The PIT is like a metronome for the computer.
 * It ticks at a regular interval, triggering IRQ 0 (timer interrupt).
 * This is used for task switching, timing, and keeping track of uptime.
 */

#ifndef TIMER_H
#define TIMER_H

#include "../types.h"

// PIT I/O ports
#define PIT_CHANNEL0    0x40    // Channel 0 data port
#define PIT_COMMAND     0x43    // Mode/Command register

// PIT frequency (1.193182 MHz)
#define PIT_FREQUENCY   1193182

// Functions
void timer_init(uint32_t frequency);
uint64_t timer_get_ticks(void);
void timer_wait(uint32_t ticks);

#endif
