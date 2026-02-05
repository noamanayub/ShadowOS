/*
 * SHADOW OS KEYBOARD DRIVER
 * =========================
 * SIMPLE EXPLANATION: This driver listens for keyboard interrupts (IRQ 1)
 * and converts scan codes (raw keyboard signals) into ASCII characters.
 * Think of it as a translator between hardware and software.
 */

#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "../../kernel/types.h"

// Keyboard I/O ports
#define KEYBOARD_DATA_PORT    0x60
#define KEYBOARD_STATUS_PORT  0x64

// Keyboard buffer size
#define KEYBOARD_BUFFER_SIZE  256

// Special keys
#define KEY_ESC       0x01
#define KEY_BACKSPACE 0x0E
#define KEY_TAB       0x0F
#define KEY_ENTER     0x1C
#define KEY_CTRL      0x1D
#define KEY_LSHIFT    0x2A
#define KEY_RSHIFT    0x36
#define KEY_ALT       0x38
#define KEY_CAPSLOCK  0x3A
#define KEY_F1        0x3B
#define KEY_F2        0x3C
#define KEY_F3        0x3D
#define KEY_F4        0x3E
#define KEY_F5        0x3F
#define KEY_F6        0x40
#define KEY_F7        0x41
#define KEY_F8        0x42
#define KEY_F9        0x43
#define KEY_F10       0x44

// Functions
void keyboard_init(void);
char keyboard_getchar(void);
bool keyboard_haschar(void);
void keyboard_clear_buffer(void);

#endif
