/*
 * SHADOW OS ICON SYSTEM IMPLEMENTATION
 * ====================================
 * Procedurally generates 3D-style icons
 */

#include "icons.h"
#include "window.h"
#include "file_browser.h"
#include "../../drivers/video/font.h"

/*
 * Initialize icon system
 */
void icons_init(void) {
    // Nothing to initialize for now
}

/*
 * Draw computer icon (3D style)
 */
static void draw_computer_icon(uint32_t x, uint32_t y, uint32_t size) {
    // Monitor screen with 3D frame
    uint32_t screen_w = size - 12;
    uint32_t screen_h = (size * 3) / 5;
    
    // Monitor shadow
    fb_fill_rect(x + 7, y + 7, screen_w, screen_h, 0x333333);
    
    // Monitor frame (silver/gray with 3D effect)
    fb_fill_rect(x + 4, y + 4, screen_w + 2, screen_h + 2, 0x95a5a6);
    // Top and left highlights
    fb_draw_rect(x + 4, y + 4, screen_w + 2, 1, 0xecf0f1);  // Top shine
    fb_draw_line(x + 4, y + 4, x + 4, y + 4 + screen_h + 2, 0xd5dbdb);  // Left shine
    // Bottom and right shadows
    fb_draw_line(x + 4, y + 5 + screen_h + 1, x + 5 + screen_w + 1, y + 5 + screen_h + 1, 0x566573);
    fb_draw_line(x + 5 + screen_w + 1, y + 4, x + 5 + screen_w + 1, y + 5 + screen_h + 1, 0x566573);
    
    // Screen (blue with gradient effect)
    fb_draw_gradient_rect(x + 6, y + 6, screen_w - 2, screen_h - 2,
                         0x3498db, 0x2980b9, true);
    // Screen reflection
    fb_draw_rect(x + 8, y + 8, screen_w - 6, 2, 0x85c1e9);
    
    // Monitor stand (3D)
    uint32_t stand_x = x + size / 2 - 6;
    uint32_t stand_y = y + 6 + screen_h;
    uint32_t stand_h = size / 5;
    // Stand shadow
    fb_fill_rect(stand_x + 2, stand_y + 2, 12, stand_h, 0x333333);
    // Stand main
    fb_fill_rect(stand_x, stand_y, 12, stand_h, 0x7f8c8d);
    // Stand highlights
    fb_draw_line(stand_x, stand_y, stand_x, stand_y + stand_h, 0xbdc3c7);
    fb_draw_line(stand_x + 11, stand_y, stand_x + 11, stand_y + stand_h, 0x566573);
    
    // Base (3D)
    uint32_t base_y = y + size - 6;
    // Base shadow
    fb_fill_rect(x + size / 4 + 2, base_y + 2, size / 2, 6, 0x333333);
    // Base main
    fb_fill_rect(x + size / 4, base_y, size / 2, 6, 0x95a5a6);
    // Base highlight
    fb_draw_rect(x + size / 4, base_y, size / 2, 1, 0xecf0f1);
    fb_draw_line(x + size / 4, base_y, x + size / 4, base_y + 5, 0xd5dbdb);
}

/*
 * Draw folder icon (3D style)
 */
static void draw_folder_icon(uint32_t x, uint32_t y, uint32_t size) {
    // Folder main body with enhanced 3D effect
    uint32_t folder_h = size - size / 4 - 5;
    uint32_t folder_y = y + size / 4;
    uint32_t folder_w = size - 10;
    
    // Shadow for depth
    fb_fill_rect(x + 7, y + size / 4 + 2, folder_w, folder_h, 0x7f6000);
    
    // Main folder body (golden yellow gradient)
    fb_draw_gradient_rect(x + 5, folder_y, folder_w, folder_h,
                         0xf1c40f, 0xf39c12, true);
    
    // Folder tab (3D)
    uint32_t tab_w = size / 2;
    uint32_t tab_h = size / 6;
    uint32_t tab_y = y + size / 6;
    // Tab shadow
    fb_fill_rect(x + 7, tab_y + 2, tab_w, tab_h, 0x7f6000);
    // Tab main
    fb_fill_rect(x + 5, tab_y, tab_w, tab_h, 0xffd700);
    // Tab highlight
    fb_draw_rect(x + 5, tab_y, tab_w, 1, 0xffeb3b);
    fb_draw_line(x + 5, tab_y, x + 5, tab_y + tab_h, 0xffe082);
    
    // Folder body 3D edges
    // Top highlight (bright)
    fb_draw_rect(x + 5, folder_y, folder_w, 2, 0xffd700);
    // Left highlight
    fb_draw_line(x + 5, folder_y, x + 5, y + size - 6, 0xffeb3b);
    fb_draw_line(x + 6, folder_y, x + 6, y + size - 6, 0xffe082);
    // Right shadow (dark)
    fb_draw_line(x + 4 + folder_w, folder_y, x + 4 + folder_w, y + size - 6, 0xd68910);
    fb_draw_line(x + 3 + folder_w, folder_y, x + 3 + folder_w, y + size - 6, 0xe67e22);
    // Bottom shadow
    fb_draw_line(x + 5, y + size - 6, x + 4 + folder_w, y + size - 6, 0xd68910);
    fb_draw_line(x + 5, y + size - 7, x + 4 + folder_w, y + size - 7, 0xe67e22);
    
    // Inner detail/paper effect
    fb_draw_rect(x + 10, folder_y + 6, folder_w - 10, 2, 0xfbb034);
    fb_draw_rect(x + 10, folder_y + 10, folder_w - 10, 2, 0xfbb034);
}

/*
 * Draw terminal icon (3D style)
 */
static void draw_terminal_icon(uint32_t x, uint32_t y, uint32_t size) {
    // Terminal window (dark background)
    fb_fill_rounded_rect(x + 5, y + 5, size - 10, size - 10, 4, RGB(30, 30, 40));
    
    // Border
    fb_draw_rounded_rect(x + 5, y + 5, size - 10, size - 10, 4, COLOR_GRAY);
    
    // Prompt symbol ">"
    fb_draw_line(x + 10, y + size / 2 - 5, x + 15, y + size / 2, RGB(0, 255, 0));
    fb_draw_line(x + 15, y + size / 2, x + 10, y + size / 2 + 5, RGB(0, 255, 0));
    
    // Cursor
    fb_fill_rect(x + 18, y + size / 2 - 4, 8, 10, RGB(0, 255, 0));
}

/*
 * Draw settings icon (gear)
 */
static void draw_settings_icon(uint32_t x, uint32_t y, uint32_t size) {
    uint32_t cx = x + size / 2;
    uint32_t cy = y + size / 2;
    uint32_t radius = size / 3;
    
    // Gear teeth (simplified as rectangles)
    for (int i = 0; i < 8; i++) {
        uint32_t angle = i * 45;
        // Draw tooth outline
        fb_fill_rect(cx - 3, cy - radius - 5, 6, 8, COLOR_GRAY);
    }
    
    // Gear body
    fb_fill_circle(cx, cy, radius, COLOR_LIGHT_GRAY);
    
    // Center hole
    fb_fill_circle(cx, cy, radius / 3, RGB(80, 80, 80));
    
    // Highlight for 3D
    fb_draw_circle(cx - 2, cy - 2, radius / 2, COLOR_WHITE);
}

/*
 * Draw network icon
 */
static void draw_network_icon(uint32_t x, uint32_t y, uint32_t size) {
    uint32_t cx = x + size / 2;
    uint32_t cy = y + size / 2;
    
    // Signal bars
    for (int i = 0; i < 4; i++) {
        uint32_t bar_h = 10 + i * 8;
        fb_fill_rect(cx - 20 + i * 12, cy + 10 - bar_h, 8, bar_h, 
                    RGB(100, 200, 255));
    }
}

/*
 * Draw trash icon
 */
static void draw_trash_icon(uint32_t x, uint32_t y, uint32_t size) {
    // Lid
    fb_fill_rect(x + 10, y + size / 4, size - 20, 4, COLOR_GRAY);
    
    // Can body
    fb_draw_gradient_rect(x + 12, y + size / 4 + 4, size - 24, size / 2,
                         COLOR_LIGHT_GRAY, COLOR_GRAY, true);
    
    // Border
    fb_draw_rect(x + 12, y + size / 4 + 4, size - 24, size / 2, COLOR_DARK_GRAY);
}

/*
 * Draw icon based on type
 */
static void draw_icon_by_type(uint32_t x, uint32_t y, uint32_t size, icon_type_t type) {
    // No shadow or background - just draw the icon
    
    switch (type) {
        case ICON_TYPE_COMPUTER:
            draw_computer_icon(x, y, size);
            break;
        case ICON_TYPE_FILES:
            draw_folder_icon(x, y, size);
            break;
        case ICON_TYPE_TERMINAL:
            draw_terminal_icon(x, y, size);
            break;
        case ICON_TYPE_SETTINGS:
            draw_settings_icon(x, y, size);
            break;
        case ICON_TYPE_NETWORK:
            draw_network_icon(x, y, size);
            break;
        case ICON_TYPE_TRASH:
            draw_trash_icon(x, y, size);
            break;
        default:
            // Default icon - simple rectangle
            fb_fill_rounded_rect(x + 5, y + 5, size - 10, size - 10, 4, 
                               COLOR_PRIMARY_BLUE);
            break;
    }
}

/*
 * Draw large icon
 */
void icons_draw_large(uint32_t x, uint32_t y, icon_type_t type) {
    draw_icon_by_type(x, y, ICON_SIZE_LARGE, type);
}

/*
 * Draw medium icon
 */
void icons_draw_medium(uint32_t x, uint32_t y, icon_type_t type) {
    draw_icon_by_type(x, y, ICON_SIZE_MEDIUM, type);
}

/*
 * Draw small icon
 */
void icons_draw_small(uint32_t x, uint32_t y, icon_type_t type) {
    draw_icon_by_type(x, y, ICON_SIZE_SMALL, type);
}

/*
 * Draw icon with label
 */
void icon_draw_with_label(uint32_t x, uint32_t y, icon_type_t type, const char* label) {
    // Draw icon
    icons_draw_large(x, y, type);
    
    // Draw label with shadow
    uint32_t label_x = x + (ICON_SIZE_LARGE - font_measure_string(label)) / 2;
    uint32_t label_y = y + ICON_SIZE_LARGE + 5;
    
    font_draw_string_shadow(label_x, label_y, label, COLOR_WHITE, COLOR_BLACK);
}

/*
 * Draw desktop icons
 */
void icons_draw_desktop(void) {
    uint32_t icon_x = 30;
    uint32_t icon_y = 80;
    uint32_t spacing = ICON_SIZE_LARGE + 30;
    
    // My Computer
    icon_draw_with_label(icon_x, icon_y, ICON_TYPE_COMPUTER, "My PC");
    
    // Files
    icon_draw_with_label(icon_x, icon_y + spacing, ICON_TYPE_FILES, "Files");
    
    // Terminal
    icon_draw_with_label(icon_x, icon_y + spacing * 2, ICON_TYPE_TERMINAL, "Terminal");
    
    // Trash
    icon_draw_with_label(icon_x, icon_y + spacing * 3, ICON_TYPE_TRASH, "Trash");
}

/*
 * Check if icon is clicked
 */
bool icon_is_clicked(uint32_t icon_x, uint32_t icon_y, int32_t mouse_x, int32_t mouse_y) {
    uint32_t icon_width = ICON_SIZE_LARGE;
    uint32_t icon_height = ICON_SIZE_LARGE + 25;  // Include label
    
    return (mouse_x >= (int32_t)icon_x && mouse_x < (int32_t)(icon_x + icon_width) &&
            mouse_y >= (int32_t)icon_y && mouse_y < (int32_t)(icon_y + icon_height));
}

/*
 * Handle icon clicks
 */
void icons_handle_click(int32_t mouse_x, int32_t mouse_y) {
    uint32_t icon_x = 30;
    uint32_t icon_y = 80;
    uint32_t spacing = ICON_SIZE_LARGE + 30;
    
    // Check My PC icon - open file browser
    if (icon_is_clicked(icon_x, icon_y, mouse_x, mouse_y)) {
        file_browser_show();
        return;
    }
    
    // Check Files icon
    if (icon_is_clicked(icon_x, icon_y + spacing, mouse_x, mouse_y)) {
        window_create("File Explorer", 220, 170, 600, 400);
        return;
    }
    
    // Check Terminal icon
    if (icon_is_clicked(icon_x, icon_y + spacing * 2, mouse_x, mouse_y)) {
        window_create_terminal("Terminal", 240, 190, 700, 450);
        return;
    }
    
    // Check Trash icon
    if (icon_is_clicked(icon_x, icon_y + spacing * 3, mouse_x, mouse_y)) {
        window_create("Recycle Bin", 260, 210, 600, 400);
        return;
    }
}
