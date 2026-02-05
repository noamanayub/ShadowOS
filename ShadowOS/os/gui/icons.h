/*
 * SHADOW OS ICON SYSTEM
 * =====================
 * SIMPLE EXPLANATION: Draws 3D-style icons with lighting, shadows, and depth.
 * Makes the desktop look modern and professional.
 */

#ifndef ICONS_H
#define ICONS_H

#include "../../kernel/types.h"
#include "../../drivers/video/framebuffer.h"

// Icon types
typedef enum {
    ICON_TYPE_FILES,
    ICON_TYPE_TERMINAL,
    ICON_TYPE_SETTINGS,
    ICON_TYPE_NETWORK,
    ICON_TYPE_INFO,
    ICON_TYPE_POWER,
    ICON_TYPE_COMPUTER,
    ICON_TYPE_TRASH
} icon_type_t;

// Icon size
#define ICON_SIZE_LARGE  64
#define ICON_SIZE_MEDIUM 48
#define ICON_SIZE_SMALL  32

// Functions
void icons_init(void);
void icons_draw_large(uint32_t x, uint32_t y, icon_type_t type);
void icons_draw_medium(uint32_t x, uint32_t y, icon_type_t type);
void icons_draw_small(uint32_t x, uint32_t y, icon_type_t type);
void icons_draw_desktop(void);

// Helper: Draw icon with label
void icon_draw_with_label(uint32_t x, uint32_t y, icon_type_t type, const char* label);

// Click detection
bool icon_is_clicked(uint32_t icon_x, uint32_t icon_y, int32_t mouse_x, int32_t mouse_y);
void icons_handle_click(int32_t mouse_x, int32_t mouse_y);

#endif
