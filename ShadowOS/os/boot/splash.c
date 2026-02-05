/*
 * SHADOW OS BOOT SPLASH SCREEN
 * ============================
 * Windows/Linux style boot animation
 */

#include "splash.h"
#include "../../drivers/video/framebuffer.h"
#include "../../drivers/video/font.h"

// Colors
#define SPLASH_BG       0x0a0a0a   // Dark background
#define SPLASH_LOGO     0x00aaff   // Blue logo
#define SPLASH_TEXT     0xffffff   // White text
#define SPLASH_PROGRESS 0x00aaff   // Blue progress bar
#define SPLASH_DOT      0x00aaff   // Loading dots

static framebuffer_info_t* fb = NULL;
static uint32_t screen_w = 0;
static uint32_t screen_h = 0;
static int animation_frame = 0;

// Simple delay loop
static void delay(uint32_t count) {
    for (volatile uint32_t i = 0; i < count * 100000; i++);
}

// Draw a filled circle (for loading animation)
static void draw_circle(int cx, int cy, int r, uint32_t color) {
    for (int y = -r; y <= r; y++) {
        for (int x = -r; x <= r; x++) {
            if (x*x + y*y <= r*r) {
                fb_put_pixel(cx + x, cy + y, color);
            }
        }
    }
}

// Draw the Shadow OS logo (stylized 'S')
static void draw_logo(int x, int y, int size) {
    uint32_t color = SPLASH_LOGO;
    int s = size;
    
    // Draw a stylized 'S' shape
    // Top curve
    for (int i = 0; i < s; i++) {
        for (int j = 0; j < s/5; j++) {
            fb_put_pixel(x + s/4 + i, y + j, color);
        }
    }
    // Left side upper
    for (int i = 0; i < s/2; i++) {
        for (int j = 0; j < s/5; j++) {
            fb_put_pixel(x + j, y + s/5 + i, color);
        }
    }
    // Middle bar
    for (int i = 0; i < s; i++) {
        for (int j = 0; j < s/5; j++) {
            fb_put_pixel(x + i, y + s/2 + j, color);
        }
    }
    // Right side lower
    for (int i = 0; i < s/2; i++) {
        for (int j = 0; j < s/5; j++) {
            fb_put_pixel(x + s - s/5 + j, y + s/2 + s/5 + i, color);
        }
    }
    // Bottom curve
    for (int i = 0; i < s; i++) {
        for (int j = 0; j < s/5; j++) {
            fb_put_pixel(x + i, y + s - s/5 + j, color);
        }
    }
}

// Draw text at position
static void draw_splash_text(int x, int y, const char* text, uint32_t color) {
    font_draw_string(x, y, text, color, 0, true);
}

void splash_init(void) {
    fb = fb_get_info();
    if (fb) {
        screen_w = fb->width;
        screen_h = fb->height;
    }
}

void splash_show(void) {
    if (!fb || !fb->address) return;
    
    // Fill background with dark color
    fb_fill_rect(0, 0, screen_w, screen_h, SPLASH_BG);
    
    // Draw logo in center
    int logo_size = 100;
    int logo_x = (screen_w - logo_size) / 2;
    int logo_y = screen_h / 3;
    draw_logo(logo_x, logo_y, logo_size);
    
    // Draw "Shadow OS" text below logo
    const char* name = "Shadow OS";
    int text_x = (screen_w - 9 * 8) / 2;  // 9 chars * 8 pixels
    int text_y = logo_y + logo_size + 30;
    draw_splash_text(text_x, text_y, name, SPLASH_TEXT);
}

void splash_progress(int percent, const char* status) {
    if (!fb) return;
    
    // Progress bar dimensions
    int bar_width = 300;
    int bar_height = 6;
    int bar_x = (screen_w - bar_width) / 2;
    int bar_y = screen_h * 2 / 3;
    
    // Draw progress bar background
    fb_fill_rect(bar_x - 2, bar_y - 2, bar_width + 4, bar_height + 4, 0x333333);
    
    // Draw progress fill
    int fill_width = (bar_width * percent) / 100;
    fb_fill_rect(bar_x, bar_y, fill_width, bar_height, SPLASH_PROGRESS);
    
    // Draw status text
    if (status) {
        int status_x = (screen_w - 40 * 8) / 2;
        int status_y = bar_y + bar_height + 20;
        // Clear previous status
        fb_fill_rect(status_x, status_y, 40 * 8, 16, SPLASH_BG);
        draw_splash_text(status_x, status_y, status, 0x888888);
    }
}

void splash_animate(void) {
    if (!fb) return;
    
    // Draw spinning dots animation (like Windows 10 boot)
    int center_x = screen_w / 2;
    int center_y = screen_h * 2 / 3 + 60;
    int radius = 25;
    int dot_radius = 4;
    int num_dots = 8;
    
    // Clear previous animation
    fb_fill_rect(center_x - 40, center_y - 40, 80, 80, SPLASH_BG);
    
    // Draw dots in a circle, with varying brightness
    for (int i = 0; i < num_dots; i++) {
        // Calculate position using simple approximation
        int angle_step = i * 45;  // 360/8 = 45 degrees per dot
        int offset = (i + animation_frame) % num_dots;
        
        // Simple sin/cos approximation for circle positions
        int dx = 0, dy = 0;
        switch (angle_step) {
            case 0:   dx = radius;  dy = 0; break;
            case 45:  dx = radius*7/10; dy = radius*7/10; break;
            case 90:  dx = 0; dy = radius; break;
            case 135: dx = -radius*7/10; dy = radius*7/10; break;
            case 180: dx = -radius; dy = 0; break;
            case 225: dx = -radius*7/10; dy = -radius*7/10; break;
            case 270: dx = 0; dy = -radius; break;
            case 315: dx = radius*7/10; dy = -radius*7/10; break;
        }
        
        // Brightness based on position in animation
        uint32_t brightness = (offset < 3) ? 0x00aaff : 0x444444;
        draw_circle(center_x + dx, center_y + dy, dot_radius, brightness);
    }
    
    animation_frame = (animation_frame + 1) % num_dots;
}

void splash_hide(void) {
    // Fade out effect (simple clear)
    if (fb) {
        fb_fill_rect(0, 0, screen_w, screen_h, 0x000000);
    }
}
