/*
 * SHADOW OS TASKBAR WITH STATUS INDICATORS
 * ========================================
 * Shows time, battery, and system status
 */

#ifndef TASKBAR_H
#define TASKBAR_H

#include "../../kernel/types.h"
#include "../../drivers/video/framebuffer.h"

#define TASKBAR_HEIGHT 40

// Initialize taskbar
void taskbar_init(void);

// Draw taskbar with all indicators
void taskbar_draw(void);

// Draw a section of taskbar (for optimization)
void taskbar_draw_section(int32_t x, int32_t width);

// Update time display
void taskbar_update_time(void);

// Update battery display
void taskbar_update_battery(void);

// Get current time as string (HH:MM:SS)
void taskbar_get_time_string(char* buffer);

// Get battery percentage (0-100)
uint32_t taskbar_get_battery_level(void);

// Check if S button clicked
bool taskbar_start_button_clicked(int32_t x, int32_t y);

// Set file browser icon state
void taskbar_set_file_browser_open(bool is_open);

// Handle taskbar icon clicks (returns true if clicked on file browser icon)
bool taskbar_handle_icon_click(int32_t x, int32_t y);

#endif
