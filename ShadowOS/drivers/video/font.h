/*
 * SHADOW OS FONT RENDERING
 * ========================
 * SIMPLE EXPLANATION: This renders text on screen using a built-in 8x16 pixel font.
 * Each character is stored as a bitmap pattern.
 */

#ifndef FONT_H
#define FONT_H

#include "../../kernel/types.h"
#include "framebuffer.h"

// Font dimensions
#define FONT_WIDTH  8
#define FONT_HEIGHT 8

// Text rendering functions
void font_draw_char(uint32_t x, uint32_t y, char c, color_t color, color_t bg_color, bool transparent_bg);
void font_draw_string(uint32_t x, uint32_t y, const char* str, color_t color, color_t bg_color, bool transparent_bg);
void font_draw_string_shadow(uint32_t x, uint32_t y, const char* str, color_t color, color_t shadow_color);
uint32_t font_measure_string(const char* str);

#endif
