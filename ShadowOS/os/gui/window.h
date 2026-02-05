/*
 * SHADOW OS WINDOW MANAGER
 * ========================
 * SIMPLE EXPLANATION: Manages multiple windows on screen - like tabs in a browser.
 * Handles z-ordering (which is on top), moving, minimizing, etc.
 */

#ifndef WINDOW_H
#define WINDOW_H

#include "../../kernel/types.h"
#include "../../drivers/video/framebuffer.h"

// Window flags
#define WINDOW_FLAG_VISIBLE     (1 << 0)
#define WINDOW_FLAG_FOCUSED     (1 << 1)
#define WINDOW_FLAG_MINIMIZED   (1 << 2)
#define WINDOW_FLAG_MAXIMIZED   (1 << 3)
#define WINDOW_FLAG_MOVABLE     (1 << 4)
#define WINDOW_FLAG_RESIZABLE   (1 << 5)
#define WINDOW_FLAG_TERMINAL    (1 << 6)

// Window structure
typedef struct window {
    uint64_t id;
    char title[64];
    uint32_t x, y;
    uint32_t width, height;
    uint32_t flags;
    uint32_t z_index;
    color_t title_bar_color;
    color_t content_bg_color;
    void* content;              // Pointer to window content buffer
    struct window* next;
} window_t;

// Window manager functions
void gui_window_manager_init(void);
window_t* window_create(const char* title, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
window_t* window_create_terminal(const char* title, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
void window_destroy(window_t* window);
void window_set_title(window_t* window, const char* title);
void window_move(window_t* window, uint32_t x, uint32_t y);
void window_resize(window_t* window, uint32_t width, uint32_t height);
void window_focus(window_t* window);
void window_minimize(window_t* window);
void window_maximize(window_t* window);
void window_close(window_t* window);

// Drawing
void window_draw(window_t* window);
void window_manager_draw_all(void);

// Get window at position (for click handling)
window_t* window_get_at_position(uint32_t x, uint32_t y);

#endif
