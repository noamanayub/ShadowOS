#ifndef SERIAL_H
#define SERIAL_H

#include "../../kernel/types.h"

// Initialize serial port COM1
void serial_init(void);

// Write a character to serial port
void serial_putchar(char c);

// Write a string to serial port
void serial_write(const char* str);

// Write a hex number to serial port
void serial_write_hex(uint64_t val);

#endif
