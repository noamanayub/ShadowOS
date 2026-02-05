/*
 * SHADOW OS MOUSE DRIVER IMPLEMENTATION
 * =====================================
 */

#include "mouse.h"
#include "../video/framebuffer.h"

static mouse_state_t mouse = {0};
static uint32_t screen_width = 1024;
static uint32_t screen_height = 768;

void mouse_init(void) {
    framebuffer_info_t* fb = fb_get_info();
    if (fb) {
        screen_width = fb->width;
        screen_height = fb->height;
    }
    
    // Initialize mouse at center of screen
    mouse.x = screen_width / 2;
    mouse.y = screen_height / 2;
    mouse.left_button = false;
    mouse.right_button = false;
    mouse.middle_button = false;
    mouse.visible = true;
}

mouse_state_t* mouse_get_state(void) {
    return &mouse;
}

void mouse_handle_interrupt(uint8_t byte1, uint8_t byte2, uint8_t byte3) {
    // Parse mouse packet
    int8_t dx = (int8_t)byte2;
    int8_t dy = -(int8_t)byte3;  // Y is inverted
    
    mouse.left_button = (byte1 & 0x01) != 0;
    mouse.right_button = (byte1 & 0x02) != 0;
    mouse.middle_button = (byte1 & 0x04) != 0;
    
    // Update position
    mouse.x += dx;
    mouse.y += dy;
    
    // Clamp to screen bounds
    if (mouse.x < 0) mouse.x = 0;
    if (mouse.x >= (int32_t)screen_width) mouse.x = screen_width - 1;
    if (mouse.y < 0) mouse.y = 0;
    if (mouse.y >= (int32_t)screen_height) mouse.y = screen_height - 1;
}

void mouse_draw_cursor(void) {
    if (!mouse.visible) return;
    
    int32_t x = mouse.x;
    int32_t y = mouse.y;
    
    // Draw a simple arrow cursor
    // Cursor is white with black outline
    
    // Outline (black)
    for (int i = 0; i < 12; i++) {
        fb_put_pixel(x, y + i, COLOR_BLACK);
        fb_put_pixel(x + i / 2, y + i, COLOR_BLACK);
    }
    fb_put_pixel(x + 4, y + 8, COLOR_BLACK);
    fb_put_pixel(x + 5, y + 9, COLOR_BLACK);
    fb_put_pixel(x + 6, y + 10, COLOR_BLACK);
    
    // Fill (white)
    for (int i = 1; i < 11; i++) {
        for (int j = 1; j < i / 2; j++) {
            fb_put_pixel(x + j, y + i, COLOR_WHITE);
        }
    }
}
