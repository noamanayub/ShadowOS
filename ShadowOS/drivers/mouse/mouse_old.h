/*
 * SHADOW OS MOUSE DRIVER
 * ======================
 * PS/2 Mouse driver with cursor support
 */

#ifndef MOUSE_H
#define MOUSE_H

#include "../../kernel/types.h"

// Mouse state structure
typedef struct {
    int32_t x;
    int32_t y;
    bool left_button;
    bool right_button;
    bool middle_button;
    bool visible;
} mouse_state_t;

// Initialize mouse driver
void mouse_init(void);

// Get current mouse state
mouse_state_t* mouse_get_state(void);

// Draw mouse cursor
void mouse_draw_cursor(void);

// Update mouse position (called from interrupt)
void mouse_handle_interrupt(uint8_t byte1, uint8_t byte2, uint8_t byte3);

#endif
