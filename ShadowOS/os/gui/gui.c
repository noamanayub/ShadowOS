/*
 * SHADOW OS GUI IMPLEMENTATION
 * ============================
 * Implements the Shadow Desktop Environment
 */

#include "gui.h"
#include "window.h"
#include "icons.h"
#include "taskbar.h"
#include "start_menu.h"
#include "file_browser.h"
#include "../../drivers/video/font.h"
#include "../../drivers/mouse/mouse.h"

// Global theme
static gui_theme_t current_theme;

// GUI state
static bool last_left_button = false;

/*
 * Load default Shadow OS theme
 * SIMPLE: Set up the look and feel with Shadow brand colors
 */
void gui_load_default_theme(void) {
    current_theme.primary_color = COLOR_PRIMARY_BLUE;      // #127ec9
    current_theme.secondary_color = COLOR_DARK_BLUE;       // #1c3846
    current_theme.background_color = RGB(240, 240, 240);   // Light gray background
    current_theme.taskbar_color = COLOR_DARK_BLUE;
    current_theme.window_title_color = COLOR_PRIMARY_BLUE;
    current_theme.text_color = COLOR_WHITE;
    current_theme.shadow_color = RGBA(0, 0, 0, 100);
    current_theme.corner_radius = 8;
    current_theme.shadow_blur = 12;
    current_theme.glass_effect_enabled = true;
}

/*
 * Set custom theme
 */
void gui_set_theme(const gui_theme_t* theme) {
    current_theme = *theme;
}

/*
 * Get current theme
 */
gui_theme_t* gui_get_theme(void) {
    return &current_theme;
}

/*
 * Initialize GUI
 * SIMPLE: Set up everything needed for the desktop environment
 */
void gui_init(void) {
    gui_load_default_theme();
    gui_window_manager_init();
    icons_init();
    mouse_init();
    taskbar_init();
    start_menu_init();
    file_browser_init();
}

/*
 * Draw desktop background with gradient
 * SIMPLE: Beautiful gradient background using brand colors
 */
void gui_draw_desktop(void) {
    framebuffer_info_t* fb_info = fb_get_info();
    
    // Draw gradient from primary blue to secondary blue
    fb_draw_gradient_rect(
        0, 0,
        fb_info->width,
        fb_info->height - 48,  // Leave space for taskbar
        current_theme.primary_color,
        current_theme.secondary_color,
        true  // Vertical gradient
    );
}

/*
 * Draw taskbar at bottom of screen
 * SIMPLE: The bar at bottom with Start button and system tray
 */
void gui_draw_taskbar(void) {
    // Use new taskbar implementation
    taskbar_draw();
}

/*
 * Draw start menu with animation
 * SIMPLE: Menu that appears when S button clicked with slide-up effect
 */
void gui_draw_start_menu(void) {
    // Use new start menu implementation
    start_menu_draw();
}

/*
 * Main GUI draw function
 * SIMPLE: Draw the entire desktop interface
 */
void gui_draw(void) {
    framebuffer_info_t* fb_info = fb_get_info();
    
    // Clear screen by drawing background rectangle
    fb_draw_rect(0, 0, fb_info->width, fb_info->height, current_theme.background_color);
    
    // Draw desktop background
    gui_draw_desktop();
    
    // Draw desktop icons
    icons_draw_desktop();
    
    // Draw windows
    window_manager_draw_all();
    
    // Draw taskbar (always on top)
    gui_draw_taskbar();
    
    // Draw start menu if open
    gui_draw_start_menu();
    
    // Draw file browser if open
    file_browser_draw();
    
    // Draw Shadow OS logo (top left)
    font_draw_string_shadow(20, 20, "Shadow OS v1.0", 
                           COLOR_WHITE, COLOR_BLACK);
    
    // Draw mouse cursor (always on top)
    mouse_draw_cursor();
}

/*
 * Redraw cursor - full screen redraw to eliminate trails
 */
void gui_redraw_cursor_only(int32_t old_x, int32_t old_y) {
    (void)old_x;  // Not needed for full redraw
    (void)old_y;  // Not needed for full redraw
    
    // Full GUI redraw to properly clear cursor trails
    // This is fast enough at 120fps
    gui_draw();
}

/*
 * Update GUI - handle mouse clicks
 */
void gui_update(void) {
    mouse_state_t* mouse = mouse_get_state();
    static int32_t last_mouse_x = 512;
    static int32_t last_mouse_y = 384;
    
    // Check if mouse moved
    bool mouse_moved = (mouse->x != last_mouse_x || mouse->y != last_mouse_y);
    
    // Detect mouse click (button pressed then released)
    if (mouse->left_button && !last_left_button) {
        // Click detected
        gui_handle_mouse(mouse->x, mouse->y, true, false);
        icons_handle_click(mouse->x, mouse->y);
        
        // Redraw after click to update UI
        gui_draw();
    }
    // Redraw cursor if mouse moved
    else if (mouse_moved) {
        gui_redraw_cursor_only(last_mouse_x, last_mouse_y);
    }
    
    last_left_button = mouse->left_button;
    last_mouse_x = mouse->x;
    last_mouse_y = mouse->y;
}

/*
 * Handle keyboard input
 */
void gui_handle_keypress(char c) {
    // Pass to start menu for search
    start_menu_handle_key(c);
    
    // Pass to file browser
    file_browser_handle_key(c);
}

/*
 * Handle mouse input
 */
void gui_handle_mouse(int32_t x, int32_t y, bool left_click, bool right_click) {
    if (!left_click) return;
    
    // Check if start button clicked
    if (taskbar_start_button_clicked(x, y)) {
        start_menu_toggle();
        return;
    }
    
    // Check if taskbar icon clicked
    if (taskbar_handle_icon_click(x, y)) {
        file_browser_toggle();
        return;
    }
    
    // Check if clicking on start menu
    bool clicked_on_start_menu = start_menu_handle_click(x, y);
    
    // Check if clicking on file browser
    bool clicked_on_browser = file_browser_handle_click(x, y);
    
    // If clicked outside both, close start menu
    if (!clicked_on_start_menu && !clicked_on_browser && !taskbar_start_button_clicked(x, y)) {
        if (start_menu_is_visible()) {
            start_menu_toggle();  // Close it
        }
    }
}
