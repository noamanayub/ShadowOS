/*
 * SHADOW OS PS/2 MOUSE DRIVER IMPLEMENTATION
 * ===========================================
 * Based on OSDev wiki: https://wiki.osdev.org/PS/2_Mouse
 */

#include "mouse.h"
#include "../video/framebuffer.h"

// I/O port inline functions
static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void io_wait(void) {
    __asm__ volatile ("outb %%al, $0x80" : : "a"(0));
}

// Global mouse state
static mouse_state_t mouse_state = {
    .x = 512,
    .y = 384,
    .left_button = false,
    .right_button = false,
    .middle_button = false,
    .visible = true,
    .packet_index = 0
};

static uint32_t screen_width = 1024;
static uint32_t screen_height = 768;
static int32_t prev_x = 512;
static int32_t prev_y = 384;

/*
 * Wait for PS/2 input buffer to be empty
 */
static void ps2_wait_write(void) {
    uint32_t timeout = 100000;
    while (timeout--) {
        if ((inb(PS2_STATUS_PORT) & 0x02) == 0) {
            return;
        }
    }
}

/*
 * Wait for PS/2 output buffer to be full
 */
static void ps2_wait_read(void) {
    uint32_t timeout = 100000;
    while (timeout--) {
        if (inb(PS2_STATUS_PORT) & 0x01) {
            return;
        }
    }
}

/*
 * Write to PS/2 command port
 */
static void ps2_write_command(uint8_t cmd) {
    ps2_wait_write();
    outb(PS2_COMMAND_PORT, cmd);
}

/*
 * Write to PS/2 data port
 */
static void ps2_write_data(uint8_t data) {
    ps2_wait_write();
    outb(PS2_DATA_PORT, data);
}

/*
 * Read from PS/2 data port
 */
static uint8_t ps2_read_data(void) {
    ps2_wait_read();
    return inb(PS2_DATA_PORT);
}

/*
 * Write command to mouse
 */
static void mouse_write(uint8_t cmd) {
    ps2_write_command(PS2_CMD_WRITE_AUX);
    ps2_write_data(cmd);
}

/*
 * Initialize PS/2 mouse
 */
void mouse_init(void) {
    framebuffer_info_t* fb = fb_get_info();
    if (fb) {
        screen_width = fb->width;
        screen_height = fb->height;
    }
    
    // Center cursor
    mouse_state.x = screen_width / 2;
    mouse_state.y = screen_height / 2;
    
    // Enable auxiliary PS/2 device
    ps2_write_command(PS2_CMD_ENABLE_AUX);
    
    // Get current configuration byte
    ps2_write_command(PS2_CMD_READ_CONFIG);
    uint8_t config = ps2_read_data();
    
    // Enable IRQ12 (mouse interrupt) and IRQ1 (keyboard)
    config |= 0x02;  // Enable mouse interrupt
    config &= ~0x20; // Enable mouse clock
    
    // Write configuration back
    ps2_write_command(PS2_CMD_WRITE_CONFIG);
    ps2_write_data(config);
    
    // Use default settings
    mouse_write(MOUSE_CMD_SET_DEFAULTS);
    ps2_read_data(); // ACK
    
    // Enable data reporting
    mouse_write(MOUSE_CMD_ENABLE);
    ps2_read_data(); // ACK
}

/*
 * Mouse interrupt handler (IRQ12)
 * Called when mouse sends data
 */
void mouse_handler(void) {
    uint8_t status = inb(PS2_STATUS_PORT);
    
    // Check if output buffer is full
    if (!(status & 0x01)) {
        return;
    }
    
    // Read byte from mouse
    uint8_t data = inb(PS2_DATA_PORT);
    
    // Add to packet buffer
    mouse_state.packet[mouse_state.packet_index] = data;
    mouse_state.packet_index++;
    
    // Process complete 3-byte packet
    if (mouse_state.packet_index == 3) {
        mouse_state.packet_index = 0;
        
        uint8_t flags = mouse_state.packet[0];
        int16_t dx = (int16_t)mouse_state.packet[1];
        int16_t dy = (int16_t)mouse_state.packet[2];
        
        // Validate packet (bit 3 must be 1)
        if (!(flags & 0x08)) {
            return;
        }
        
        // Extract button states
        mouse_state.left_button = (flags & 0x01) != 0;
        mouse_state.right_button = (flags & 0x02) != 0;
        mouse_state.middle_button = (flags & 0x04) != 0;
        
        // Apply sign extension if negative
        if (flags & 0x10) {
            dx |= 0xFF00;
        }
        if (flags & 0x20) {
            dy |= 0xFF00;
        }
        
        // Scale movement for better responsiveness (increased from 2x to 4x)
        dx *= 4;
        dy *= 4;
        
        // Update position (Y is inverted in PS/2)
        mouse_state.x += dx;
        mouse_state.y -= dy;
        
        // Clamp to screen bounds
        if (mouse_state.x < 0) mouse_state.x = 0;
        if (mouse_state.x >= (int32_t)screen_width) mouse_state.x = screen_width - 1;
        if (mouse_state.y < 0) mouse_state.y = 0;
        if (mouse_state.y >= (int32_t)screen_height) mouse_state.y = screen_height - 1;
    }
}

/*
 * Get current mouse state
 */
mouse_state_t* mouse_get_state(void) {
    return &mouse_state;
}

/*
 * Draw mouse cursor (arrow)
 */
void mouse_draw_cursor(void) {
    if (!mouse_state.visible) return;
    
    int32_t x = mouse_state.x;
    int32_t y = mouse_state.y;
    
    // Arrow cursor design (11x18 pixels)
    static const char cursor[18][12] = {
        "X           ",
        "XX          ",
        "X.X         ",
        "X..X        ",
        "X...X       ",
        "X....X      ",
        "X.....X     ",
        "X......X    ",
        "X.......X   ",
        "X........X  ",
        "X.....XXXXX ",
        "X..X..X     ",
        "X.X X..X    ",
        "XX  X..X    ",
        "X    X..X   ",
        "     X..X   ",
        "      X..X  ",
        "      XX    "
    };
    
    color_t white = 0xFFFFFFFF;
    color_t black = 0xFF000000;
    
    for (int row = 0; row < 18; row++) {
        for (int col = 0; col < 11; col++) {
            int32_t px = x + col;
            int32_t py = y + row;
            
            // Bounds check
            if (px < 0 || px >= (int32_t)screen_width) continue;
            if (py < 0 || py >= (int32_t)screen_height) continue;
            
            if (cursor[row][col] == 'X') {
                fb_put_pixel(px, py, white);
            } else if (cursor[row][col] == '.') {
                fb_put_pixel(px, py, black);
            }
        }
    }
}
