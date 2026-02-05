/*
 * SHADOW OS TASKBAR IMPLEMENTATION
 * ================================
 * Live time, battery, and system tray
 */

#include "taskbar.h"
#include "../../drivers/video/font.h"
#include "../../kernel/int/timer.h"

// Time tracking (in ticks, 100 Hz = 10ms per tick)
static uint64_t start_ticks = 0;
static uint32_t hours = 0;
static uint32_t minutes = 0;
static uint32_t seconds = 0;

// Battery simulation (would read from ACPI in real implementation)
static uint32_t battery_level = 85;
static bool battery_charging = false;

// Window tracking
static bool file_browser_open = false;

/*
 * Initialize taskbar
 */
void taskbar_init(void) {
    start_ticks = timer_get_ticks();
    hours = 12;  // Start at 12:00:00
    minutes = 0;
    seconds = 0;
}

/*
 * Update current time
 */
void taskbar_update_time(void) {
    uint64_t current_ticks = timer_get_ticks();
    uint64_t elapsed = current_ticks - start_ticks;
    
    // Convert ticks to seconds (100 ticks = 1 second)
    uint64_t total_seconds = elapsed / 100;
    
    seconds = total_seconds % 60;
    minutes = (total_seconds / 60) % 60;
    hours = ((total_seconds / 3600) + 12) % 24;  // Start from 12:00
}

/*
 * Get time as string
 */
void taskbar_get_time_string(char* buffer) {
    // Format: HH:MM:SS
    buffer[0] = '0' + (hours / 10);
    buffer[1] = '0' + (hours % 10);
    buffer[2] = ':';
    buffer[3] = '0' + (minutes / 10);
    buffer[4] = '0' + (minutes % 10);
    buffer[5] = ':';
    buffer[6] = '0' + (seconds / 10);
    buffer[7] = '0' + (seconds % 10);
    buffer[8] = '\0';
}

/*
 * Get battery level
 */
uint32_t taskbar_get_battery_level(void) {
    // In real implementation, read from ACPI
    // For now, simulate slow drain
    static uint64_t last_drain = 0;
    uint64_t now = timer_get_ticks();
    
    if (now - last_drain > 10000 && !battery_charging) {  // Every 100 seconds
        if (battery_level > 0) battery_level--;
        last_drain = now;
    }
    
    return battery_level;
}

/*
 * Update battery status
 */
void taskbar_update_battery(void) {
    battery_level = taskbar_get_battery_level();
}

/*
 * Draw battery icon
 */
static void draw_battery_icon(uint32_t x, uint32_t y, uint32_t level) {
    framebuffer_info_t* fb = fb_get_info();
    
    // Battery outline
    fb_draw_rect(x, y + 4, 24, 14, 0xFFFFFF);
    fb_draw_rect(x + 1, y + 5, 22, 12, 0x000000);
    
    // Battery terminal
    fb_draw_rect(x + 24, y + 7, 3, 6, 0xFFFFFF);
    
    // Battery fill (green/yellow/red based on level)
    color_t fill_color;
    if (level > 50) {
        fill_color = 0x00FF00;  // Green
    } else if (level > 20) {
        fill_color = 0xFFFF00;  // Yellow
    } else {
        fill_color = 0xFF0000;  // Red
    }
    
    uint32_t fill_width = (20 * level) / 100;
    fb_draw_rect(x + 2, y + 6, fill_width, 10, fill_color);
    
    // Battery percentage text
    char percent[5];
    percent[0] = '0' + (level / 10);
    percent[1] = '0' + (level % 10);
    percent[2] = '%';
    percent[3] = '\0';
    
    font_draw_string(x + 30, y + 6, percent, 0xFFFFFF, 0, true);
}

/*
 * Draw time display
 */
static void draw_time_display(uint32_t x, uint32_t y) {
    char time_str[9];
    taskbar_get_time_string(time_str);
    font_draw_string(x, y, time_str, 0xFFFFFF, 0, true);
}

/*
 * Draw start button (S icon)
 */
static void draw_start_button(uint32_t x, uint32_t y) {
    // Shadow OS blue gradient button - larger and more visible
    fb_draw_rect(x, y, 55, 32, 0xFFFFFF);  // White border
    fb_draw_rect(x + 1, y + 1, 53, 30, 0x127ec9);  // Blue fill
    fb_draw_rect(x + 2, y + 2, 51, 28, 0x0d5a8f);  // Darker blue
    
    // Draw "S" in center - larger font
    font_draw_string(x + 20, y + 10, "S", 0xFFFFFF, 0, true);
}

/*
 * Main taskbar draw function
 */
// Draw a section of taskbar (for cursor redraw optimization)
void taskbar_draw_section(int32_t x, int32_t width) {
    framebuffer_info_t* fb = fb_get_info();
    
    // Just redraw the taskbar background section
    fb_draw_rect(x, fb->height - TASKBAR_HEIGHT, width, TASKBAR_HEIGHT, 0x2c3e50);
    
    // If section includes icons, redraw them
    // For now, just keep it simple with background
}

void taskbar_draw(void) {
    framebuffer_info_t* fb = fb_get_info();
    
    // Update time and battery
    taskbar_update_time();
    taskbar_update_battery();
    
    // Draw taskbar background (dark)
    fb_draw_rect(0, fb->height - TASKBAR_HEIGHT, fb->width, TASKBAR_HEIGHT, 0x1c3846);
    
    // Draw start button (left side) - match click detection position
    draw_start_button(5, fb->height - TASKBAR_HEIGHT + 5);
    
    // Draw file browser icon if open
    if (file_browser_open) {
        uint32_t icon_x = 70;
        uint32_t icon_y = fb->height - TASKBAR_HEIGHT + 4;
        
        // Icon background (raised button)
        fb_draw_rect(icon_x, icon_y, 32, 32, 0x34495e);
        fb_draw_rect(icon_x, icon_y, 32, 1, 0x5a6c7d);  // Top highlight
        fb_draw_rect(icon_x, icon_y, 1, 32, 0x5a6c7d);  // Left highlight
        
        // Draw folder icon
        fb_draw_rect(icon_x + 8, icon_y + 10, 8, 3, 0xf39c12);  // Tab
        fb_draw_rect(icon_x + 6, icon_y + 13, 20, 12, 0xf1c40f);  // Body
        fb_draw_rect(icon_x + 7, icon_y + 14, 18, 10, 0xf39c12);  // Shadow
        fb_draw_rect(icon_x + 8, icon_y + 16, 16, 1, 0xffd700);  // Highlight
    }
    
    // Draw time (right side)
    draw_time_display(fb->width - 90, fb->height - 25);
    
    // Draw battery (right side, before time)
    uint32_t battery = taskbar_get_battery_level();
    draw_battery_icon(fb->width - 180, fb->height - 28, battery);
}

/*
 * Check if start button clicked
 */
bool taskbar_start_button_clicked(int32_t x, int32_t y) {
    framebuffer_info_t* fb = fb_get_info();
    
    // Start button is at (5, fb->height - 35) with size 55x32
    uint32_t btn_x = 5;
    uint32_t btn_y = fb->height - TASKBAR_HEIGHT + 5;
    uint32_t btn_width = 55;
    uint32_t btn_height = 32;
    
    bool clicked = (x >= (int32_t)btn_x && x <= (int32_t)(btn_x + btn_width) && 
                    y >= (int32_t)btn_y && y <= (int32_t)(btn_y + btn_height));
    
    return clicked;
}

/*
 * Set file browser open state
 */
void taskbar_set_file_browser_open(bool is_open) {
    file_browser_open = is_open;
}

/*
 * Handle clicks on taskbar icons
 */
bool taskbar_handle_icon_click(int32_t x, int32_t y) {
    framebuffer_info_t* fb = fb_get_info();
    uint32_t taskbar_y = fb->height - TASKBAR_HEIGHT;
    
    // Check if click is on taskbar
    if (y < (int32_t)taskbar_y) {
        return false;
    }
    
    // Check file browser icon (70, taskbar_y + 4, 32x32)
    if (file_browser_open) {
        uint32_t icon_x = 70;
        uint32_t icon_y = taskbar_y + 4;
        if (x >= (int32_t)icon_x && x <= (int32_t)(icon_x + 32) &&
            y >= (int32_t)icon_y && y <= (int32_t)(icon_y + 32)) {
            return true;  // Clicked file browser icon
        }
    }
    
    return false;
}
