/*
 * SHADOW OS START MENU IMPLEMENTATION
 * ===================================
 * Windows-style Start menu with search
 */

#include "start_menu.h"
#include "taskbar.h"
#include "../../drivers/video/framebuffer.h"
#include "../../drivers/video/font.h"

#define TASKBAR_HEIGHT 40

static start_menu_t menu;

// String utilities
static size_t str_len(const char* str) {
    size_t len = 0;
    while (str[len]) len++;
    return len;
}

static void str_copy(char* dst, const char* src, size_t max_len) {
    size_t i = 0;
    while (src[i] && i < max_len - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

static bool str_contains(const char* haystack, const char* needle) {
    if (!needle[0]) return true;
    
    for (size_t i = 0; haystack[i]; i++) {
        size_t j = 0;
        while (needle[j] && (haystack[i + j] | 0x20) == (needle[j] | 0x20)) {
            j++;
        }
        if (!needle[j]) return true;
    }
    return false;
}

/*
 * Initialize start menu
 */
void start_menu_init(void) {
    menu.visible = false;
    menu.search_text[0] = '\0';
    menu.search_cursor = 0;
    menu.selected_index = 0;
    menu.app_count = 0;
    
    // Add default applications
    start_menu_add_app("File Explorer", "Browse files and folders", 0);
    start_menu_add_app("Terminal", "Command line interface", 1);
    start_menu_add_app("Settings", "System configuration", 2);
    start_menu_add_app("Calculator", "Basic calculator", 0);
    start_menu_add_app("Text Editor", "Edit text files", 0);
    start_menu_add_app("System Info", "View system information", 4);
    start_menu_add_app("Task Manager", "Manage running processes", 2);
    start_menu_add_app("Network", "Network settings", 3);
    start_menu_add_app("Security Center", "Security & privacy", 2);
    start_menu_add_app("Power Options", "Power management", 5);
}

/*
 * Show/hide menu
 */
void start_menu_show(void) {
    menu.visible = true;
    menu.search_text[0] = '\0';
    menu.search_cursor = 0;
}

void start_menu_hide(void) {
    menu.visible = false;
}

void start_menu_toggle(void) {
    menu.visible = !menu.visible;
    if (menu.visible) {
        menu.search_text[0] = '\0';
        menu.search_cursor = 0;
    }
}

/*
 * Add application
 */
void start_menu_add_app(const char* name, const char* desc, uint32_t icon_type) {
    if (menu.app_count >= MAX_APPS) return;
    
    app_entry_t* app = &menu.apps[menu.app_count];
    str_copy(app->name, name, MAX_APP_NAME);
    str_copy(app->description, desc, 64);
    app->installed = true;
    app->icon_type = icon_type;
    
    menu.app_count++;
}

/*
 * Draw search box
 */
static void draw_search_box(uint32_t x, uint32_t y, uint32_t width) {
    framebuffer_info_t* fb = fb_get_info();
    
    // Box background
    fb_draw_rect(x, y, width, 30, 0xFFFFFF);
    fb_draw_rect(x + 1, y + 1, width - 2, 28, 0x2c3e50);
    
    // Search icon
    font_draw_string(x + 5, y + 8, "Q", 0x127ec9, 0, true);
    
    // Search text
    if (menu.search_cursor > 0) {
        font_draw_string(x + 25, y + 8, menu.search_text, 0xFFFFFF, 0, true);
    } else {
        font_draw_string(x + 25, y + 8, "Search applications...", 0x7f8c8d, 0, true);
    }
}

/*
 * Draw application entry
 */
static void draw_app_entry(uint32_t x, uint32_t y, app_entry_t* app, bool selected) {
    framebuffer_info_t* fb = fb_get_info();
    uint32_t width = 350;
    uint32_t height = 50;
    
    // Background (highlight if selected)
    if (selected) {
        fb_draw_rect(x, y, width, height, 0x127ec9);
    } else {
        fb_draw_rect(x, y, width, height, 0x34495e);
    }
    
    // App name
    font_draw_string(x + 10, y + 10, app->name, 0xFFFFFF, 0, true);
    
    // App description (smaller, gray)
    font_draw_string(x + 10, y + 28, app->description, 0xbdc3c7, 0, true);
}

/*
 * Draw start menu
 */
void start_menu_draw(void) {
    if (!menu.visible) return;
    
    framebuffer_info_t* fb = fb_get_info();
    
    uint32_t menu_width = 400;
    uint32_t menu_height = 500;
    uint32_t menu_x = 10;
    uint32_t menu_y = fb->height - 40 - menu_height;
    
    // Menu background with shadow - transparent black
    fb_draw_rect(menu_x + 2, menu_y + 2, menu_width, menu_height, 0x80000000);  // Shadow
    fb_draw_rect(menu_x, menu_y, menu_width, menu_height, 0xB0000000);  // Transparent black (70% opacity)
    
    // Title
    font_draw_string(menu_x + 15, menu_y + 15, "Shadow OS", 0xFFFFFF, 0, true);
    
    // Close button (X) in top-right corner
    uint32_t close_x = menu_x + menu_width - 30;
    uint32_t close_y = menu_y + 10;
    fb_draw_rect(close_x, close_y, 20, 20, 0xe74c3c);  // Red background
    font_draw_string(close_x + 5, close_y + 3, "X", 0xFFFFFF, 0, true);
    
    // Search box
    draw_search_box(menu_x + 15, menu_y + 45, menu_width - 30);
    
    // Applications list
    uint32_t list_y = menu_y + 90;
    uint32_t visible_apps = 0;
    
    for (uint32_t i = 0; i < menu.app_count && visible_apps < 7; i++) {
        app_entry_t* app = &menu.apps[i];
        
        // Filter by search
        if (menu.search_cursor > 0) {
            if (!str_contains(app->name, menu.search_text)) {
                continue;
            }
        }
        
        bool selected = (visible_apps == menu.selected_index);
        draw_app_entry(menu_x + 15, list_y + (visible_apps * 55), app, selected);
        visible_apps++;
    }
    
    // Footer
    font_draw_string(menu_x + 15, menu_y + menu_height - 20, 
                    "Use arrow keys to navigate, Enter to launch", 0x95a5a6, 0, true);
}

/*
 * Handle keyboard input
 */
void start_menu_handle_key(char c) {
    if (!menu.visible) return;
    
    if (c == '\b') {  // Backspace
        if (menu.search_cursor > 0) {
            menu.search_cursor--;
            menu.search_text[menu.search_cursor] = '\0';
        }
    } else if (c >= 32 && c <= 126) {  // Printable characters
        if (menu.search_cursor < 63) {
            menu.search_text[menu.search_cursor++] = c;
            menu.search_text[menu.search_cursor] = '\0';
        }
    }
}

/*
 * Handle mouse click
 */
bool start_menu_handle_click(int32_t x, int32_t y) {
    if (!menu.visible) return false;
    
    framebuffer_info_t* fb = fb_get_info();
    
    uint32_t menu_width = 400;
    uint32_t menu_height = 500;
    uint32_t menu_x = 10;
    uint32_t menu_y = fb->height - 40 - menu_height;
    uint32_t list_y = menu_y + 90;
    
    // Check close button first
    uint32_t close_x = menu_x + menu_width - 30;
    uint32_t close_y = menu_y + 10;
    if (x >= close_x && x <= close_x + 20 &&
        y >= close_y && y <= close_y + 20) {
        start_menu_hide();
        return true;
    }
    
    // Check if click is within menu bounds
    if (x < menu_x || x > menu_x + menu_width ||
        y < menu_y || y > menu_y + menu_height) {
        return false;  // Click outside menu
    }
    
    // Check if clicked on an app
    uint32_t visible_apps = 0;
    for (uint32_t i = 0; i < menu.app_count && visible_apps < 7; i++) {
        app_entry_t* app = &menu.apps[i];
        
        // Filter by search
        if (menu.search_cursor > 0) {
            if (!str_contains(app->name, menu.search_text)) {
                continue;
            }
        }
        
        uint32_t app_y = list_y + (visible_apps * 55);
        if (x >= menu_x + 15 && x <= menu_x + 365 &&
            y >= app_y && y <= app_y + 50) {
            // App clicked! (TODO: Launch application)
            start_menu_hide();
            return true;
        }
        
        visible_apps++;
    }
    
    return true;  // Click was within menu (but not on specific app)
}

/*
 * Check if start menu is visible
 */
bool start_menu_is_visible(void) {
    return menu.visible;
}
