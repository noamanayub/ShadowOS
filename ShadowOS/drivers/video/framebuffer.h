/*
 * SHADOW OS FRAMEBUFFER DRIVER
 * ============================
 * SIMPLE EXPLANATION: The framebuffer is like a canvas in memory.
 * Each pixel's color is stored as ARGB (Alpha, Red, Green, Blue).
 * We write to this memory, and the graphics card displays it on screen.
 * This gives us modern high-resolution graphics instead of old VGA modes.
 */

#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "../../kernel/types.h"

// Color type (32-bit ARGB)
typedef uint32_t color_t;

// Color construction macro
#define RGB(r, g, b) ((uint32_t)(0xFF000000 | ((r) << 16) | ((g) << 8) | (b)))
#define RGBA(r, g, b, a) ((uint32_t)(((a) << 24) | ((r) << 16) | ((g) << 8) | (b)))

// Shadow OS brand colors
#define COLOR_PRIMARY_BLUE   RGB(0x12, 0x7e, 0xc9)
#define COLOR_DARK_BLUE      RGB(0x1c, 0x38, 0x46)
#define COLOR_WHITE          RGB(255, 255, 255)
#define COLOR_BLACK          RGB(0, 0, 0)
#define COLOR_GRAY           RGB(128, 128, 128)
#define COLOR_LIGHT_GRAY     RGB(200, 200, 200)
#define COLOR_DARK_GRAY      RGB(64, 64, 64)

// Framebuffer info structure
typedef struct {
    uint64_t address;         // Physical framebuffer address
    uint32_t width;           // Width in pixels
    uint32_t height;          // Height in pixels
    uint32_t pitch;           // Bytes per scanline
    uint8_t bpp;              // Bits per pixel
    bool initialized;         // Is framebuffer set up?
} framebuffer_info_t;

// Basic drawing functions
void fb_init(uint64_t addr, uint32_t width, uint32_t height, uint32_t pitch, uint8_t bpp);
void fb_clear(color_t color);
void fb_put_pixel(uint32_t x, uint32_t y, color_t color);
color_t fb_get_pixel(uint32_t x, uint32_t y);
void fb_draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, color_t color);
void fb_fill_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, color_t color);
void fb_draw_line(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, color_t color);
void fb_draw_circle(uint32_t cx, uint32_t cy, uint32_t radius, color_t color);
void fb_fill_circle(uint32_t cx, uint32_t cy, uint32_t radius, color_t color);

// Advanced drawing functions
void fb_draw_rounded_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t radius, color_t color);
void fb_fill_rounded_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t radius, color_t color);
void fb_draw_gradient_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, color_t color1, color_t color2, bool vertical);
void fb_draw_shadow(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t blur_radius);

// Color manipulation
color_t color_blend(color_t src, color_t dst, uint8_t alpha);
color_t color_lerp(color_t color1, color_t color2, float t);
uint8_t color_get_alpha(color_t color);
uint8_t color_get_red(color_t color);
uint8_t color_get_green(color_t color);
uint8_t color_get_blue(color_t color);

// Get framebuffer info
framebuffer_info_t* fb_get_info(void);

#endif
