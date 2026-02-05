/*
 * SHADOW OS TERMINAL/SHELL
 * ========================
 * SIMPLE EXPLANATION: Like Linux bash - a command-line interface.
 * Users type commands, and the shell executes them.
 */

#ifndef TERMINAL_H
#define TERMINAL_H

#include "../../kernel/types.h"

// Terminal buffer size
#define TERMINAL_WIDTH 80
#define TERMINAL_HEIGHT 25
#define TERMINAL_BUFFER_SIZE 4096

// Terminal state
typedef struct {
    char buffer[TERMINAL_BUFFER_SIZE];
    uint32_t cursor_x;
    uint32_t cursor_y;
    uint32_t buffer_pos;
    bool initialized;
} terminal_t;

// Functions
void terminal_init(void);
void terminal_clear(void);
void terminal_putchar(char c);
void terminal_write(const char* str);
void terminal_writeline(const char* str);
void terminal_process_command(const char* cmd);

// Built-in commands
void cmd_ls(void);
void cmd_cd(const char* path);
void cmd_cat(const char* filename);
void cmd_echo(const char* text);
void cmd_clear(void);
void cmd_help(void);

#endif
