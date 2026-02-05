/*
 * SHADOW OS PS/2 MOUSE DRIVER
 * ===========================
 * Real PS/2 mouse hardware driver with interrupt support
 * Based on OSDev wiki PS/2 Mouse specification
 */

#ifndef MOUSE_H
#define MOUSE_H

#include "../../kernel/types.h"

// PS/2 Controller Ports
#define PS2_DATA_PORT    0x60
#define PS2_STATUS_PORT  0x64
#define PS2_COMMAND_PORT 0x64

// PS/2 Commands
#define PS2_CMD_ENABLE_AUX    0xA8
#define PS2_CMD_DISABLE_AUX   0xA7
#define PS2_CMD_READ_CONFIG   0x20
#define PS2_CMD_WRITE_CONFIG  0x60
#define PS2_CMD_WRITE_AUX     0xD4

// Mouse Commands
#define MOUSE_CMD_RESET       0xFF
#define MOUSE_CMD_ENABLE      0xF4
#define MOUSE_CMD_DISABLE     0xF5
#define MOUSE_CMD_SET_DEFAULTS 0xF6
#define MOUSE_CMD_SET_RATE    0xF3

// Mouse state structure
typedef struct {
    int32_t x;
    int32_t y;
    bool left_button;
    bool right_button;
    bool middle_button;
    bool visible;
    
    // PS/2 packet buffer
    uint8_t packet[3];
    uint8_t packet_index;
} mouse_state_t;

// Mouse driver functions
void mouse_init(void);
void mouse_handler(void);
mouse_state_t* mouse_get_state(void);
void mouse_draw_cursor(void);

#endif
