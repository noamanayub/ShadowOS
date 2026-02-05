/*
 * SHADOW OS KEYBOARD DRIVER IMPLEMENTATION
 * ========================================
 * Handles PS/2 keyboard input
 */

#include "keyboard.h"
#include "../../kernel/int/pic.h"
#include "../../kernel/int/idt.h"

// Keyboard state
static bool shift_pressed = false;
static bool ctrl_pressed = false;
static bool alt_pressed = false;
static bool caps_lock = false;

// Circular buffer for keyboard input
static char keyboard_buffer[KEYBOARD_BUFFER_SIZE];
static uint32_t buffer_read_pos = 0;
static uint32_t buffer_write_pos = 0;
static uint32_t buffer_count = 0;

// US QWERTY keyboard layout (scan code to ASCII)
static const char scancode_to_ascii[128] = {
    0,    0,   '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,    '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*',  0,   ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0
};

// Shifted characters
static const char scancode_to_ascii_shift[128] = {
    0,    0,   '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,    'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,    '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*',  0,   ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,   0,   0,   0,   0,   0,   0
};

/*
 * Add character to buffer
 * SIMPLE: Put typed character in queue
 */
static void keyboard_buffer_put(char c) {
    if (buffer_count < KEYBOARD_BUFFER_SIZE) {
        keyboard_buffer[buffer_write_pos] = c;
        buffer_write_pos = (buffer_write_pos + 1) % KEYBOARD_BUFFER_SIZE;
        buffer_count++;
    }
}

/*
 * Keyboard interrupt handler
 * SIMPLE: This is called every time a key is pressed/released
 */
static void keyboard_handler(void) {
    uint8_t scancode = inb(KEYBOARD_DATA_PORT);
    
    // Check if key release (bit 7 set)
    bool key_released = (scancode & 0x80) != 0;
    scancode &= 0x7F;  // Remove release bit
    
    // Handle special keys
    if (scancode == KEY_LSHIFT || scancode == KEY_RSHIFT) {
        shift_pressed = !key_released;
    } else if (scancode == KEY_CTRL) {
        ctrl_pressed = !key_released;
    } else if (scancode == KEY_ALT) {
        alt_pressed = !key_released;
    } else if (scancode == KEY_CAPSLOCK && !key_released) {
        caps_lock = !caps_lock;
    } else if (!key_released) {
        // Convert scan code to ASCII
        char c = 0;
        
        bool use_shift = shift_pressed ^ caps_lock;  // XOR for proper behavior
        
        if (use_shift && scancode < 128) {
            c = scancode_to_ascii_shift[scancode];
        } else if (scancode < 128) {
            c = scancode_to_ascii[scancode];
        }
        
        // Add to buffer if valid character
        if (c != 0) {
            keyboard_buffer_put(c);
        }
    }
    
    // Send EOI to PIC
    pic_send_eoi(1);  // IRQ 1
}

/*
 * Initialize keyboard driver
 * SIMPLE: Set up keyboard to send us interrupts
 */
void keyboard_init(void) {
    // Register keyboard interrupt handler (IRQ 1 = INT 33)
    register_interrupt_handler(33, keyboard_handler);
    
    // Unmask keyboard IRQ
    pic_unmask_irq(1);
}

/*
 * Get character from keyboard buffer (blocking)
 * SIMPLE: Wait for user to type something, then return it
 */
char keyboard_getchar(void) {
    // Wait until character available
    while (buffer_count == 0) {
        __asm__ volatile("hlt");  // Halt until interrupt
    }
    
    // Get character from buffer
    char c = keyboard_buffer[buffer_read_pos];
    buffer_read_pos = (buffer_read_pos + 1) % KEYBOARD_BUFFER_SIZE;
    buffer_count--;
    
    return c;
}

/*
 * Check if character available (non-blocking)
 * SIMPLE: Is there anything in the keyboard buffer?
 */
bool keyboard_haschar(void) {
    return buffer_count > 0;
}

/*
 * Clear keyboard buffer
 * SIMPLE: Throw away all buffered keystrokes
 */
void keyboard_clear_buffer(void) {
    buffer_read_pos = 0;
    buffer_write_pos = 0;
    buffer_count = 0;
}
