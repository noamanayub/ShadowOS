/*
 * SHADOW OS FRAMEBUFFER IMPLEMENTATION
 * ====================================
 * Implements modern graphics using framebuffer
 */

#include "framebuffer.h"

// Global framebuffer info
static framebuffer_info_t fb_info = {0};

/*
 * Initialize framebuffer
 * SIMPLE: Set up the canvas for drawing
 */
void fb_init(uint64_t addr, uint32_t width, uint32_t height, uint32_t pitch, uint8_t bpp) {
    fb_info.address = addr;
    fb_info.width = width;
    fb_info.height = height;
    fb_info.pitch = pitch;
    fb_info.bpp = bpp;
    fb_info.initialized = true;
}

/*
 * Get framebuffer info
 */
framebuffer_info_t* fb_get_info(void) {
    return &fb_info;
}

/*
 * Put pixel at (x, y)
 * SIMPLE: Paint a dot on the canvas
 */
void fb_put_pixel(uint32_t x, uint32_t y, color_t color) {
    if (!fb_info.initialized || x >= fb_info.width || y >= fb_info.height) {
        return;
    }
    
    uint32_t* pixel = (uint32_t*)(fb_info.address + y * fb_info.pitch + x * 4);
    *pixel = color;
}

/*
 * Get pixel at (x, y)
 */
color_t fb_get_pixel(uint32_t x, uint32_t y) {
    if (!fb_info.initialized || x >= fb_info.width || y >= fb_info.height) {
        return 0;
    }
    
    uint32_t* pixel = (uint32_t*)(fb_info.address + y * fb_info.pitch + x * 4);
    return *pixel;
}

/*
 * Clear entire screen
 * SIMPLE: Fill canvas with one color
 */
void fb_clear(color_t color) {
    for (uint32_t y = 0; y < fb_info.height; y++) {
        for (uint32_t x = 0; x < fb_info.width; x++) {
            fb_put_pixel(x, y, color);
        }
    }
}

/*
 * Draw rectangle outline
 */
void fb_draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, color_t color) {
    // Top and bottom
    for (uint32_t i = 0; i < width; i++) {
        fb_put_pixel(x + i, y, color);
        fb_put_pixel(x + i, y + height - 1, color);
    }
    
    // Left and right
    for (uint32_t i = 0; i < height; i++) {
        fb_put_pixel(x, y + i, color);
        fb_put_pixel(x + width - 1, y + i, color);
    }
}

/*
 * Fill rectangle
 */
void fb_fill_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, color_t color) {
    for (uint32_t dy = 0; dy < height; dy++) {
        for (uint32_t dx = 0; dx < width; dx++) {
            fb_put_pixel(x + dx, y + dy, color);
        }
    }
}

/*
 * Draw line (Bresenham's algorithm)
 */
void fb_draw_line(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, color_t color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    
    // Handle vertical line
    if (dx == 0) {
        int start = (y1 < y2) ? y1 : y2;
        int end = (y1 < y2) ? y2 : y1;
        for (int y = start; y <= end; y++) {
            fb_put_pixel(x1, y, color);
        }
        return;
    }
    
    // Handle horizontal line
    if (dy == 0) {
        int start = (x1 < x2) ? x1 : x2;
        int end = (x1 < x2) ? x2 : x1;
        for (int x = start; x <= end; x++) {
            fb_put_pixel(x, y1, color);
        }
        return;
    }
    
    // General case - Bresenham's
    int ax = (dx < 0) ? -dx : dx;
    int ay = (dy < 0) ? -dy : dy;
    int sx = (dx < 0) ? -1 : 1;
    int sy = (dy < 0) ? -1 : 1;
    
    int x = x1;
    int y = y1;
    
    if (ax > ay) {
        int d = 2 * ay - ax;
        while (x != x2) {
            fb_put_pixel(x, y, color);
            if (d > 0) {
                y += sy;
                d -= 2 * ax;
            }
            d += 2 * ay;
            x += sx;
        }
    } else {
        int d = 2 * ax - ay;
        while (y != y2) {
            fb_put_pixel(x, y, color);
            if (d > 0) {
                x += sx;
                d -= 2 * ay;
            }
            d += 2 * ax;
            y += sy;
        }
    }
    
    fb_put_pixel(x2, y2, color);
}

/*
 * Draw circle (midpoint circle algorithm)
 */
void fb_draw_circle(uint32_t cx, uint32_t cy, uint32_t radius, color_t color) {
    int x = radius;
    int y = 0;
    int err = 0;
    
    while (x >= y) {
        fb_put_pixel(cx + x, cy + y, color);
        fb_put_pixel(cx + y, cy + x, color);
        fb_put_pixel(cx - y, cy + x, color);
        fb_put_pixel(cx - x, cy + y, color);
        fb_put_pixel(cx - x, cy - y, color);
        fb_put_pixel(cx - y, cy - x, color);
        fb_put_pixel(cx + y, cy - x, color);
        fb_put_pixel(cx + x, cy - y, color);
        
        if (err <= 0) {
            y += 1;
            err += 2*y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2*x + 1;
        }
    }
}

/*
 * Fill circle
 */
void fb_fill_circle(uint32_t cx, uint32_t cy, uint32_t radius, color_t color) {
    for (int y = -radius; y <= (int)radius; y++) {
        for (int x = -radius; x <= (int)radius; x++) {
            if (x*x + y*y <= (int)(radius*radius)) {
                fb_put_pixel(cx + x, cy + y, color);
            }
        }
    }
}

/*
 * Draw rounded rectangle
 * SIMPLE: Rectangle with round corners like modern UI
 */
void fb_draw_rounded_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t radius, color_t color) {
    // Draw lines
    fb_draw_line(x + radius, y, x + width - radius, y, color);                      // Top
    fb_draw_line(x + radius, y + height, x + width - radius, y + height, color);    // Bottom
    fb_draw_line(x, y + radius, x, y + height - radius, color);                     // Left
    fb_draw_line(x + width, y + radius, x + width, y + height - radius, color);     // Right
    
    // Draw corner arcs (simplified as circles at corners)
    // Top-left
    fb_draw_circle(x + radius, y + radius, radius, color);
    // Top-right
    fb_draw_circle(x + width - radius, y + radius, radius, color);
    // Bottom-left
    fb_draw_circle(x + radius, y + height - radius, radius, color);
    // Bottom-right
    fb_draw_circle(x + width - radius, y + height - radius, radius, color);
}

/*
 * Fill rounded rectangle
 */
void fb_fill_rounded_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t radius, color_t color) {
    // Fill main rectangle
    fb_fill_rect(x + radius, y, width - 2 * radius, height, color);
    fb_fill_rect(x, y + radius, radius, height - 2 * radius, color);
    fb_fill_rect(x + width - radius, y + radius, radius, height - 2 * radius, color);
    
    // Fill corner circles
    fb_fill_circle(x + radius, y + radius, radius, color);
    fb_fill_circle(x + width - radius, y + radius, radius, color);
    fb_fill_circle(x + radius, y + height - radius, radius, color);
    fb_fill_circle(x + width - radius, y + height - radius, radius, color);
}

/*
 * Draw gradient rectangle
 * SIMPLE: Smooth color transition - looks modern and professional
 */
void fb_draw_gradient_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, color_t color1, color_t color2, bool vertical) {
    if (vertical) {
        // Vertical gradient (top to bottom)
        for (uint32_t dy = 0; dy < height; dy++) {
            float t = (float)dy / (float)height;
            color_t color = color_lerp(color1, color2, t);
            for (uint32_t dx = 0; dx < width; dx++) {
                fb_put_pixel(x + dx, y + dy, color);
            }
        }
    } else {
        // Horizontal gradient (left to right)
        for (uint32_t dx = 0; dx < width; dx++) {
            float t = (float)dx / (float)width;
            color_t color = color_lerp(color1, color2, t);
            for (uint32_t dy = 0; dy < height; dy++) {
                fb_put_pixel(x + dx, y + dy, color);
            }
        }
    }
}

/*
 * Draw drop shadow
 * SIMPLE: Dark blurred area behind objects - adds depth
 */
void fb_draw_shadow(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t blur_radius) {
    // Simplified shadow - just a translucent black rectangle
    color_t shadow_color = RGBA(0, 0, 0, 128);
    
    for (uint32_t dy = 0; dy < height + blur_radius; dy++) {
        for (uint32_t dx = 0; dx < width + blur_radius; dx++) {
            color_t bg = fb_get_pixel(x + dx, y + dy);
            color_t blended = color_blend(shadow_color, bg, 128);
            fb_put_pixel(x + dx, y + dy, blended);
        }
    }
}

/*
 * Color manipulation functions
 */

uint8_t color_get_alpha(color_t color) {
    return (color >> 24) & 0xFF;
}

uint8_t color_get_red(color_t color) {
    return (color >> 16) & 0xFF;
}

uint8_t color_get_green(color_t color) {
    return (color >> 8) & 0xFF;
}

uint8_t color_get_blue(color_t color) {
    return color & 0xFF;
}

/*
 * Blend two colors with alpha
 * SIMPLE: Mix two colors together - for transparency effects
 */
color_t color_blend(color_t src, color_t dst, uint8_t alpha) {
    uint8_t src_r = color_get_red(src);
    uint8_t src_g = color_get_green(src);
    uint8_t src_b = color_get_blue(src);
    
    uint8_t dst_r = color_get_red(dst);
    uint8_t dst_g = color_get_green(dst);
    uint8_t dst_b = color_get_blue(dst);
    
    uint8_t out_r = (src_r * alpha + dst_r * (255 - alpha)) / 255;
    uint8_t out_g = (src_g * alpha + dst_g * (255 - alpha)) / 255;
    uint8_t out_b = (src_b * alpha + dst_b * (255 - alpha)) / 255;
    
    return RGB(out_r, out_g, out_b);
}

/*
 * Linear interpolate between two colors
 * SIMPLE: Create smooth transition between colors
 */
color_t color_lerp(color_t color1, color_t color2, float t) {
    if (t <= 0.0f) return color1;
    if (t >= 1.0f) return color2;
    
    uint8_t r1 = color_get_red(color1);
    uint8_t g1 = color_get_green(color1);
    uint8_t b1 = color_get_blue(color1);
    
    uint8_t r2 = color_get_red(color2);
    uint8_t g2 = color_get_green(color2);
    uint8_t b2 = color_get_blue(color2);
    
    uint8_t r = r1 + (uint8_t)((r2 - r1) * t);
    uint8_t g = g1 + (uint8_t)((g2 - g1) * t);
    uint8_t b = b1 + (uint8_t)((b2 - b1) * t);
    
    return RGB(r, g, b);
}
