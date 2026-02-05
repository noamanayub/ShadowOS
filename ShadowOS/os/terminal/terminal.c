/*
 * SHADOW OS TERMINAL IMPLEMENTATION
 * =================================
 * Basic shell with Linux-like commands
 */

#include "terminal.h"
#include "../../drivers/video/framebuffer.h"
#include "../../drivers/video/font.h"

static terminal_t terminal;

/*
 * Compare strings
 */
static bool str_equals(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] && s2[i]) {
        if (s1[i] != s2[i]) return false;
        i++;
    }
    return s1[i] == s2[i];
}

/*
 * String starts with prefix
 */
static bool str_starts_with(const char* str, const char* prefix) {
    int i = 0;
    while (prefix[i]) {
        if (str[i] != prefix[i]) return false;
        i++;
    }
    return true;
}

/*
 * Initialize terminal
 */
void terminal_init(void) {
    terminal.cursor_x = 0;
    terminal.cursor_y = 0;
    terminal.buffer_pos = 0;
    terminal.initialized = true;
    
    for (int i = 0; i < TERMINAL_BUFFER_SIZE; i++) {
        terminal.buffer[i] = '\0';
    }
    
    terminal_writeline("Shadow OS Terminal v1.0");
    terminal_writeline("Type 'help' for available commands");
    terminal_write("$ ");
}

/*
 * Clear terminal
 */
void terminal_clear(void) {
    terminal.cursor_x = 0;
    terminal.cursor_y = 0;
    terminal.buffer_pos = 0;
    
    // In full implementation, clear screen area
}

/*
 * Put character
 */
void terminal_putchar(char c) {
    if (c == '\n') {
        terminal.cursor_x = 0;
        terminal.cursor_y++;
        if (terminal.cursor_y >= TERMINAL_HEIGHT) {
            terminal.cursor_y = TERMINAL_HEIGHT - 1;
            // Scroll up (not implemented yet)
        }
    } else if (c == '\b') {
        if (terminal.cursor_x > 0) {
            terminal.cursor_x--;
        }
    } else {
        // Add to buffer
        if (terminal.buffer_pos < TERMINAL_BUFFER_SIZE - 1) {
            terminal.buffer[terminal.buffer_pos++] = c;
        }
        terminal.cursor_x++;
        if (terminal.cursor_x >= TERMINAL_WIDTH) {
            terminal.cursor_x = 0;
            terminal.cursor_y++;
        }
    }
}

/*
 * Write string
 */
void terminal_write(const char* str) {
    int i = 0;
    while (str[i]) {
        terminal_putchar(str[i]);
        i++;
    }
}

/*
 * Write line (with newline)
 */
void terminal_writeline(const char* str) {
    terminal_write(str);
    terminal_putchar('\n');
}

/*
 * Process command
 */
void terminal_process_command(const char* cmd) {
    if (str_equals(cmd, "help")) {
        cmd_help();
    } else if (str_equals(cmd, "ls")) {
        cmd_ls();
    } else if (str_equals(cmd, "clear")) {
        cmd_clear();
    } else if (str_starts_with(cmd, "echo ")) {
        cmd_echo(cmd + 5);
    } else if (str_starts_with(cmd, "cd ")) {
        cmd_cd(cmd + 3);
    } else if (str_starts_with(cmd, "cat ")) {
        cmd_cat(cmd + 4);
    } else if (str_equals(cmd, "")) {
        // Empty command
    } else {
        terminal_write("Command not found: ");
        terminal_writeline(cmd);
    }
    
    terminal_write("$ ");
}

/*
 * Built-in commands
 */

void cmd_help(void) {
    terminal_writeline("Available commands:");
    terminal_writeline("  help     - Show this help");
    terminal_writeline("  ls       - List files");
    terminal_writeline("  cd       - Change directory");
    terminal_writeline("  cat      - Display file contents");
    terminal_writeline("  echo     - Print text");
    terminal_writeline("  clear    - Clear screen");
}

void cmd_ls(void) {
    terminal_writeline("bin/");
    terminal_writeline("boot/");
    terminal_writeline("home/");
    terminal_writeline("kernel");
}

void cmd_cd(const char* path) {
    terminal_write("Changed directory to: ");
    terminal_writeline(path);
}

void cmd_cat(const char* filename) {
    terminal_write("Contents of ");
    terminal_write(filename);
    terminal_writeline(":");
    terminal_writeline("(File system not yet implemented)");
}

void cmd_echo(const char* text) {
    terminal_writeline(text);
}

void cmd_clear(void) {
    terminal_clear();
}
