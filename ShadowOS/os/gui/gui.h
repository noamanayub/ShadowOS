/*
 * SHADOW OS GUI SYSTEM
 * ===================
 * SIMPLE EXPLANATION: This is the Shadow Desktop Environment.
 * It creates the beautiful UI with taskbar, windows, icons, and effects.
 */

#ifndef GUI_H
#define GUI_H

#include "../../kernel/types.h"
#include "../../drivers/video/framebuffer.h"

// GUI element types
typedef enum {
    GUI_ELEMENT_BUTTON,
    GUI_ELEMENT_LABEL,
    GUI_ELEMENT_TEXTBOX,
    GUI_ELEMENT_WINDOW,
    GUI_ELEMENT_ICON
} gui_element_type_t;

// GUI theme structure
typedef struct {
    color_t primary_color;        // #127ec9
    color_t secondary_color;      // #1c3846
    color_t background_color;
    color_t taskbar_color;
    color_t window_title_color;
    color_t text_color;
    color_t shadow_color;
    uint32_t corner_radius;
    uint32_t shadow_blur;
    bool glass_effect_enabled;
} gui_theme_t;

// Initialize GUI system
void gui_init(void);

// Theme management
void gui_set_theme(const gui_theme_t* theme);
gui_theme_t* gui_get_theme(void);
void gui_load_default_theme(void);

// Main drawing function
void gui_draw(void);
void gui_redraw_cursor_only(int32_t old_x, int32_t old_y);
void gui_update(void);
void gui_draw_desktop(void);
void gui_draw_taskbar(void);
void gui_draw_start_menu(void);

// Input handling
void gui_handle_keypress(char c);
void gui_handle_mouse(int32_t x, int32_t y, bool left_click, bool right_click);

// Window management (defined in window.h/c)
void gui_window_manager_init(void);

#endif
