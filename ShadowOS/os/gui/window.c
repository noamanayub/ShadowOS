/*
 * SHADOW OS WINDOW MANAGER IMPLEMENTATION
 * =======================================
 */

#include "window.h"
#include "gui.h"
#include "../../kernel/mem/memory.h"
#include "../../drivers/video/font.h"

// Window list (z-ordered, head is top-most)
static window_t* window_list_head = NULL;
static uint64_t next_window_id = 1;

// Title bar height
#define TITLE_BAR_HEIGHT 32
#define BUTTON_SIZE 20

/*
 * Initialize window manager
 */
void gui_window_manager_init(void) {
    window_list_head = NULL;
    next_window_id = 1;
    
    // Create some demo windows
    window_t* win1 = window_create("File Explorer", 100, 100, 600, 400);
    window_t* win2 = window_create("System Info", 200, 200, 400, 300);
}

/*
 * Create new window
 * SIMPLE: Add new window to desktop
 */
window_t* window_create(const char* title, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    window_t* window = (window_t*)kmalloc(sizeof(window_t));
    if (window == NULL) {
        return NULL;
    }
    
    window->id = next_window_id++;
    window->x = x;
    window->y = y;
    window->width = width;
    window->height = height;
    window->flags = WINDOW_FLAG_VISIBLE | WINDOW_FLAG_MOVABLE | WINDOW_FLAG_RESIZABLE;
    window->z_index = next_window_id;
    window->content = NULL;
    
    // Copy title
    int i = 0;
    while (title[i] && i < 63) {
        window->title[i] = title[i];
        i++;
    }
    window->title[i] = '\0';
    
    // Set colors from theme
    gui_theme_t* theme = gui_get_theme();
    window->title_bar_color = theme->window_title_color;
    window->content_bg_color = COLOR_WHITE;
    
    // Add to list (at front - highest z-index)
    window->next = window_list_head;
    window_list_head = window;
    
    return window;
}

/*
 * Create terminal window
 * SIMPLE: Add new terminal window to desktop
 */
window_t* window_create_terminal(const char* title, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    window_t* window = window_create(title, x, y, width, height);
    if (window) {
        window->flags |= WINDOW_FLAG_TERMINAL;
        window->content_bg_color = RGB(30, 30, 40);  // Dark terminal background
    }
    return window;
}

/*
 * Destroy window
 */
void window_destroy(window_t* window) {
    if (window == NULL) {
        return;
    }
    
    // Remove from list
    if (window_list_head == window) {
        window_list_head = window->next;
    } else {
        window_t* current = window_list_head;
        while (current->next != NULL) {
            if (current->next == window) {
                current->next = window->next;
                break;
            }
            current = current->next;
        }
    }
    
    // Free memory
    if (window->content != NULL) {
        kfree(window->content);
    }
    kfree(window);
}

/*
 * Set window title
 */
void window_set_title(window_t* window, const char* title) {
    int i = 0;
    while (title[i] && i < 63) {
        window->title[i] = title[i];
        i++;
    }
    window->title[i] = '\0';
}

/*
 * Move window to new position
 */
void window_move(window_t* window, uint32_t x, uint32_t y) {
    window->x = x;
    window->y = y;
}

/*
 * Resize window
 */
void window_resize(window_t* window, uint32_t width, uint32_t height) {
    window->width = width;
    window->height = height;
}

/*
 * Focus window (bring to front)
 */
void window_focus(window_t* window) {
    if (window == window_list_head) {
        return;  // Already focused
    }
    
    // Remove from current position
    window_t* current = window_list_head;
    while (current->next != NULL) {
        if (current->next == window) {
            current->next = window->next;
            break;
        }
        current = current->next;
    }
    
    // Add to front
    window->next = window_list_head;
    window_list_head = window;
}

/*
 * Minimize window
 */
void window_minimize(window_t* window) {
    window->flags |= WINDOW_FLAG_MINIMIZED;
    window->flags &= ~WINDOW_FLAG_VISIBLE;
}

/*
 * Maximize window
 */
void window_maximize(window_t* window) {
    framebuffer_info_t* fb_info = fb_get_info();
    
    if (window->flags & WINDOW_FLAG_MAXIMIZED) {
        // Restore
        window->flags &= ~WINDOW_FLAG_MAXIMIZED;
        // TODO: Restore previous size/position
    } else {
        // Maximize
        window->flags |= WINDOW_FLAG_MAXIMIZED;
        window->x = 0;
        window->y = 0;
        window->width = fb_info->width;
        window->height = fb_info->height - 48;  // Leave room for taskbar
    }
}

/*
 * Close window
 */
void window_close(window_t* window) {
    window_destroy(window);
}

/*
 * Draw window
 * SIMPLE: Draw window with title bar, content area, and buttons
 */
void window_draw(window_t* window) {
    if (!(window->flags & WINDOW_FLAG_VISIBLE)) {
        return;
    }
    
    gui_theme_t* theme = gui_get_theme();
    
    // Draw shadow
    fb_draw_shadow(window->x + 4, window->y + 4, 
                  window->width, window->height + TITLE_BAR_HEIGHT,
                  theme->shadow_blur);
    
    // Draw title bar with gradient
    color_t title_color1 = window->title_bar_color;
    color_t title_color2 = color_blend(title_color1, COLOR_BLACK, 200);
    
    fb_draw_gradient_rect(window->x, window->y,
                         window->width, TITLE_BAR_HEIGHT,
                         title_color1, title_color2, false);
    
    // Round top corners
    fb_fill_circle(window->x + theme->corner_radius, 
                  window->y + theme->corner_radius,
                  theme->corner_radius, title_color1);
    fb_fill_circle(window->x + window->width - theme->corner_radius,
                  window->y + theme->corner_radius,
                  theme->corner_radius, title_color2);
    
    // Draw window title
    font_draw_string(window->x + 10, window->y + 8,
                    window->title, COLOR_WHITE, 0, true);
    
    // Draw window buttons (minimize, maximize, close)
    uint32_t btn_x = window->x + window->width - 30;
    uint32_t btn_y = window->y + 6;
    
    // Close button (red)
    fb_fill_circle(btn_x, btn_y + 10, 8, RGB(220, 50, 50));
    
    // Maximize button (yellow)
    fb_fill_circle(btn_x - 25, btn_y + 10, 8, RGB(220, 220, 50));
    
    // Minimize button (green)
    fb_fill_circle(btn_x - 50, btn_y + 10, 8, RGB(50, 220, 50));
    
    // Draw content area
    fb_fill_rect(window->x, window->y + TITLE_BAR_HEIGHT,
                window->width, window->height,
                window->content_bg_color);
    
    // Draw border
    fb_draw_rect(window->x, window->y,
                window->width, window->height + TITLE_BAR_HEIGHT,
                RGB(100, 100, 100));
    
    // Draw content based on window type
    if (window->flags & WINDOW_FLAG_TERMINAL) {
        // Terminal window - draw terminal content
        color_t text_color = RGB(0, 255, 0);  // Green text
        uint32_t line_height = 12;
        uint32_t content_x = window->x + 10;
        uint32_t content_y = window->y + TITLE_BAR_HEIGHT + 10;
        
        font_draw_string(content_x, content_y, 
                        "Shadow OS Terminal v1.0", text_color, 0, true);
        font_draw_string(content_x, content_y + line_height,
                        "Type 'help' for commands", text_color, 0, true);
        font_draw_string(content_x, content_y + line_height * 3,
                        "$ _", text_color, 0, true);
    } else {
        // Regular window content
        font_draw_string(window->x + 20, window->y + TITLE_BAR_HEIGHT + 20,
                        "Window content goes here...", COLOR_BLACK, 0, true);
    }
}

/*
 * Draw all windows (back to front based on z-index)
 */
void window_manager_draw_all(void) {
    // Draw from back to front (reverse order of list)
    // First, count windows
    int count = 0;
    window_t* current = window_list_head;
    while (current != NULL) {
        if (current->flags & WINDOW_FLAG_VISIBLE) {
            count++;
        }
        current = current->next;
    }
    
    // Draw in reverse order (back to front)
    for (int i = count - 1; i >= 0; i--) {
        current = window_list_head;
        int idx = 0;
        while (current != NULL) {
            if ((current->flags & WINDOW_FLAG_VISIBLE) && idx == i) {
                window_draw(current);
                break;
            }
            if (current->flags & WINDOW_FLAG_VISIBLE) {
                idx++;
            }
            current = current->next;
        }
    }
}

/*
 * Get window at position (for mouse clicks)
 */
window_t* window_get_at_position(uint32_t x, uint32_t y) {
    window_t* current = window_list_head;
    
    while (current != NULL) {
        if ((current->flags & WINDOW_FLAG_VISIBLE) &&
            x >= current->x && x < current->x + current->width &&
            y >= current->y && y < current->y + current->height + TITLE_BAR_HEIGHT) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}
