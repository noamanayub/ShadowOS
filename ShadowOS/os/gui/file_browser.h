/*
 * SHADOW OS FILE SYSTEM BROWSER
 * ==============================
 * Browse local disks and user folders
 */

#ifndef FILE_BROWSER_H
#define FILE_BROWSER_H

#include "../../kernel/types.h"

#define MAX_PATH 256
#define MAX_FILES 50
#define MAX_FILENAME 64

// File/folder entry
typedef struct {
    char name[MAX_FILENAME];
    bool is_directory;
    uint64_t size;
    uint32_t icon_type;
} file_entry_t;

// File browser state
typedef struct {
    bool visible;
    char current_path[MAX_PATH];
    file_entry_t entries[MAX_FILES];
    uint32_t entry_count;
    uint32_t scroll_offset;
    uint32_t selected_index;
} file_browser_t;

// Initialize file browser
void file_browser_init(void);

// Show/hide browser
void file_browser_show(void);
void file_browser_hide(void);
void file_browser_toggle(void);

// Navigate
void file_browser_open_path(const char* path);
void file_browser_go_back(void);
void file_browser_refresh(void);

// Draw
void file_browser_draw(void);

// Input handling
bool file_browser_handle_click(int32_t x, int32_t y);
void file_browser_handle_key(char c);

// Add entry (for simulation)
void file_browser_add_entry(const char* name, bool is_dir, uint64_t size);

#endif
