/*
 * SHADOW OS START MENU
 * ====================
 * Software list with search functionality
 */

#ifndef START_MENU_H
#define START_MENU_H

#include "../../kernel/types.h"

#define MAX_APPS 20
#define MAX_APP_NAME 32

// Application entry
typedef struct {
    char name[MAX_APP_NAME];
    char description[64];
    bool installed;
    uint32_t icon_type;
} app_entry_t;

// Start menu state
typedef struct {
    bool visible;
    char search_text[64];
    uint32_t search_cursor;
    uint32_t selected_index;
    app_entry_t apps[MAX_APPS];
    uint32_t app_count;
} start_menu_t;

// Initialize start menu
void start_menu_init(void);

// Show/hide start menu
void start_menu_show(void);
void start_menu_hide(void);
void start_menu_toggle(void);

// Draw start menu
void start_menu_draw(void);

// Handle input
void start_menu_handle_key(char c);
bool start_menu_handle_click(int32_t x, int32_t y);
bool start_menu_is_visible(void);

// Add application to list
void start_menu_add_app(const char* name, const char* desc, uint32_t icon_type);

// Search functionality
void start_menu_search(const char* query);

#endif
