/*
 * SHADOW OS FILE BROWSER IMPLEMENTATION
 * =====================================
 * Windows-style file explorer
 */

#include "file_browser.h"
#include "taskbar.h"
#include "../../drivers/video/framebuffer.h"
#include "../../drivers/video/font.h"
#include "../../kernel/mem/memory.h"

static file_browser_t browser;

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

static bool str_equal(const char* s1, const char* s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 == *s2;
}

/*
 * Initialize file browser
 */
void file_browser_init(void) {
    browser.visible = false;
    browser.current_path[0] = '\0';
    browser.entry_count = 0;
    browser.scroll_offset = 0;
    browser.selected_index = 0;
}

/*
 * Show/hide browser
 */
void file_browser_show(void) {
    browser.visible = true;
    file_browser_open_path("This PC");
    taskbar_set_file_browser_open(true);
}

void file_browser_hide(void) {
    browser.visible = false;
    taskbar_set_file_browser_open(false);
}

void file_browser_toggle(void) {
    if (browser.visible) {
        file_browser_hide();
    } else {
        file_browser_show();
    }
}

/*
 * Add file/folder entry
 */
void file_browser_add_entry(const char* name, bool is_dir, uint64_t size) {
    if (browser.entry_count >= MAX_FILES) return;
    
    file_entry_t* entry = &browser.entries[browser.entry_count];
    str_copy(entry->name, name, MAX_FILENAME);
    entry->is_directory = is_dir;
    entry->size = size;
    entry->icon_type = is_dir ? 0 : 1;
    
    browser.entry_count++;
}

/*
 * Load directory contents
 */
static void load_directory(const char* path) {
    browser.entry_count = 0;
    
    if (str_equal(path, "This PC")) {
        // Show drives
        file_browser_add_entry("Local Disk (C:)", true, 0);
        file_browser_add_entry("Local Disk (D:)", true, 0);
        file_browser_add_entry("USB Drive (E:)", true, 0);
        
    } else if (str_equal(path, "Local Disk (C:)")) {
        // C: drive contents
        file_browser_add_entry("..", true, 0);  // Go back
        file_browser_add_entry("Program Files", true, 0);
        file_browser_add_entry("Program Files (x86)", true, 0);
        file_browser_add_entry("Windows", true, 0);
        file_browser_add_entry("Users", true, 0);
        file_browser_add_entry("Shadow", true, 0);
        
    } else if (str_equal(path, "Users")) {
        // Users folder
        file_browser_add_entry("..", true, 0);
        file_browser_add_entry("Shadow", true, 0);
        file_browser_add_entry("Public", true, 0);
        file_browser_add_entry("Guest", true, 0);
        
    } else if (str_equal(path, "Shadow")) {
        // User's home folder
        file_browser_add_entry("..", true, 0);
        file_browser_add_entry("Desktop", true, 0);
        file_browser_add_entry("Documents", true, 0);
        file_browser_add_entry("Downloads", true, 0);
        file_browser_add_entry("Pictures", true, 0);
        file_browser_add_entry("Music", true, 0);
        file_browser_add_entry("Videos", true, 0);
        
    } else if (str_equal(path, "Documents")) {
        // Documents folder
        file_browser_add_entry("..", true, 0);
        file_browser_add_entry("readme.txt", false, 1024);
        file_browser_add_entry("project.pdf", false, 52480);
        file_browser_add_entry("notes.txt", false, 2048);
        file_browser_add_entry("Work", true, 0);
        file_browser_add_entry("Personal", true, 0);
        
    } else {
        // Default empty directory
        file_browser_add_entry("..", true, 0);
    }
}

/*
 * Navigate to path
 */
void file_browser_open_path(const char* path) {
    str_copy(browser.current_path, path, MAX_PATH);
    load_directory(path);
    browser.selected_index = 0;
    browser.scroll_offset = 0;
}

/*
 * Format file size
 */
static void format_size(uint64_t size, char* buffer) {
    if (size == 0) {
        buffer[0] = '-';
        buffer[1] = '\0';
    } else if (size < 1024) {
        // Bytes
        buffer[0] = '0' + (size % 10);
        buffer[1] = ' ';
        buffer[2] = 'B';
        buffer[3] = '\0';
    } else if (size < 1024 * 1024) {
        // KB
        uint32_t kb = size / 1024;
        buffer[0] = '0' + (kb / 10);
        buffer[1] = '0' + (kb % 10);
        buffer[2] = ' ';
        buffer[3] = 'K';
        buffer[4] = 'B';
        buffer[5] = '\0';
    } else {
        // MB
        uint32_t mb = size / (1024 * 1024);
        buffer[0] = '0' + (mb / 10);
        buffer[1] = '0' + (mb % 10);
        buffer[2] = ' ';
        buffer[3] = 'M';
        buffer[4] = 'B';
        buffer[5] = '\0';
    }
}

/*
 * Draw address bar
 */
static void draw_address_bar(uint32_t x, uint32_t y, uint32_t width) {
    framebuffer_info_t* fb = fb_get_info();
    
    // Background
    fb_draw_rect(x, y, width, 30, 0xFFFFFF);
    fb_draw_rect(x + 1, y + 1, width - 2, 28, 0x34495e);
    
    // Path
    font_draw_string(x + 10, y + 8, browser.current_path, 0xFFFFFF, 0, true);
}

/*
 * Draw file entry
 */
static void draw_file_entry(uint32_t x, uint32_t y, file_entry_t* entry, bool selected) {
    framebuffer_info_t* fb = fb_get_info();
    uint32_t width = 700;
    uint32_t height = 30;
    
    // Background
    if (selected) {
        fb_draw_rect(x, y, width, height, 0x3498db);
    }
    
    // Icon (folder or file) with 3D effect
    if (entry->is_directory) {
        // 3D Folder icon - golden yellow
        // Shadow
        fb_draw_rect(x + 7, y + 7, 22, 18, 0x7f6000);
        // Main body
        fb_draw_rect(x + 5, y + 5, 22, 18, 0xf39c12);
        // Tab
        fb_draw_rect(x + 5, y + 5, 10, 4, 0xf1c40f);
        // Highlight for 3D effect
        fb_draw_rect(x + 6, y + 6, 20, 1, 0xffd700);  // Top shine
        fb_draw_line(x + 6, y + 7, x + 6, y + 21, 0xffb347);  // Left shine
        // Dark edge for depth
        fb_draw_line(x + 26, y + 6, x + 26, y + 22, 0xd68910);  // Right edge
        fb_draw_line(x + 6, y + 22, x + 26, y + 22, 0xd68910);  // Bottom edge
        // Inner detail
        fb_draw_rect(x + 8, y + 10, 16, 10, 0xfbb034);
    } else {
        // 3D File icon - white/gray
        // Shadow
        fb_draw_rect(x + 7, y + 7, 18, 20, 0x555555);
        // Main body
        fb_draw_rect(x + 5, y + 5, 18, 20, 0xFFFFFF);
        // Folded corner
        fb_draw_rect(x + 18, y + 5, 5, 5, 0xe0e0e0);
        fb_draw_line(x + 18, y + 5, x + 18, y + 10, 0xc0c0c0);
        fb_draw_line(x + 18, y + 10, x + 23, y + 5, 0xc0c0c0);
        // Highlight
        fb_draw_line(x + 6, y + 6, x + 6, y + 23, 0xf5f5f5);  // Left shine
        // Lines representing text
        fb_draw_rect(x + 8, y + 12, 10, 1, 0x3498db);
        fb_draw_rect(x + 8, y + 15, 12, 1, 0x3498db);
        fb_draw_rect(x + 8, y + 18, 8, 1, 0x3498db);
    }
    
    // Name
    font_draw_string(x + 35, y + 8, entry->name, selected ? 0xFFFFFF : 0xecf0f1, 0, true);
    
    // Size (if file)
    if (!entry->is_directory) {
        char size_str[16];
        format_size(entry->size, size_str);
        font_draw_string(x + 600, y + 8, size_str, selected ? 0xFFFFFF : 0x95a5a6, 0, true);
    }
}

/*
 * Draw file browser window
 */
void file_browser_draw(void) {
    if (!browser.visible) return;
    
    framebuffer_info_t* fb = fb_get_info();
    
    uint32_t win_width = 800;
    uint32_t win_height = 600;
    uint32_t win_x = (fb->width - win_width) / 2;
    uint32_t win_y = (fb->height - win_height) / 2;
    
    // Window shadow
    fb_draw_rect(win_x + 3, win_y + 3, win_width, win_height, 0x80000000);
    
    // Window background - transparent black (70% opacity)
    fb_draw_rect(win_x, win_y, win_width, win_height, 0xB0000000);
    
    // Title bar with gradient
    fb_draw_rect(win_x, win_y, win_width, 35, 0x127ec9);
    fb_draw_rect(win_x, win_y, win_width, 1, 0x3498db);  // Top highlight
    font_draw_string(win_x + 10, win_y + 10, "File Explorer", 0xFFFFFF, 0, true);
    
    // Window controls (right to left) - 3D style buttons
    // Close button (red with 3D effect)
    fb_draw_rect(win_x + win_width - 42, win_y + 5, 37, 27, 0xFFFFFF);  // Border
    fb_draw_rect(win_x + win_width - 41, win_y + 6, 35, 25, 0xe74c3c);  // Main
    fb_draw_rect(win_x + win_width - 40, win_y + 7, 33, 23, 0xc0392b);  // Shadow
    // X icon - larger and clearer
    fb_draw_line(win_x + win_width - 35, win_y + 12, win_x + win_width - 20, win_y + 25, 0xFFFFFF);
    fb_draw_line(win_x + win_width - 20, win_y + 12, win_x + win_width - 35, win_y + 25, 0xFFFFFF);
    fb_draw_line(win_x + win_width - 34, win_y + 12, win_x + win_width - 19, win_y + 25, 0xFFFFFF);  // Thicker
    fb_draw_line(win_x + win_width - 19, win_y + 12, win_x + win_width - 34, win_y + 25, 0xFFFFFF);
    
    // Maximize button (green with 3D effect)
    fb_draw_rect(win_x + win_width - 84, win_y + 5, 37, 27, 0xFFFFFF);  // Border
    fb_draw_rect(win_x + win_width - 83, win_y + 6, 35, 25, 0x27ae60);  // Main
    fb_draw_rect(win_x + win_width - 82, win_y + 7, 33, 23, 0x229954);  // Shadow
    // Square icon with 3D effect
    fb_draw_rect(win_x + win_width - 77, win_y + 12, 20, 16, 0xFFFFFF);
    fb_draw_rect(win_x + win_width - 76, win_y + 13, 18, 14, 0x27ae60);
    fb_draw_rect(win_x + win_width - 75, win_y + 14, 16, 1, 0x52be80);  // Top highlight
    
    // Minimize button (yellow with 3D effect)
    fb_draw_rect(win_x + win_width - 126, win_y + 5, 37, 27, 0xFFFFFF);  // Border
    fb_draw_rect(win_x + win_width - 125, win_y + 6, 35, 25, 0xf39c12);  // Main
    fb_draw_rect(win_x + win_width - 124, win_y + 7, 33, 23, 0xe67e22);  // Shadow
    // Line icon - thicker and more visible
    fb_draw_rect(win_x + win_width - 118, win_y + 22, 20, 3, 0xFFFFFF);
    fb_draw_rect(win_x + win_width - 118, win_y + 21, 20, 1, 0xffffff);  // Top highlight
    
    // Address bar
    draw_address_bar(win_x + 10, win_y + 45, win_width - 20);
    
    // File list
    uint32_t list_y = win_y + 85;
    uint32_t visible_count = (win_height - 100) / 35;
    
    for (uint32_t i = browser.scroll_offset; 
         i < browser.entry_count && i < browser.scroll_offset + visible_count; 
         i++) {
        bool selected = (i == browser.selected_index);
        draw_file_entry(win_x + 10, list_y + ((i - browser.scroll_offset) * 35), 
                       &browser.entries[i], selected);
    }
    
    // Status bar
    char status[64];
    status[0] = '0' + (browser.entry_count / 10);
    status[1] = '0' + (browser.entry_count % 10);
    status[2] = ' ';
    status[3] = 'i';
    status[4] = 't';
    status[5] = 'e';
    status[6] = 'm';
    status[7] = 's';
    status[8] = '\0';
    
    fb_draw_rect(win_x, win_y + win_height - 25, win_width, 25, 0x34495e);
    font_draw_string(win_x + 10, win_y + win_height - 18, status, 0xFFFFFF, 0, true);
}

/*
 * Handle mouse click
 */
bool file_browser_handle_click(int32_t x, int32_t y) {
    if (!browser.visible) return false;
    
    framebuffer_info_t* fb = fb_get_info();
    
    uint32_t win_width = 800;
    uint32_t win_height = 600;
    uint32_t win_x = (fb->width - win_width) / 2;
    uint32_t win_y = (fb->height - win_height) / 2;
    
    // Check if click is outside the window
    if (x < (int32_t)win_x || x > (int32_t)(win_x + win_width) ||
        y < (int32_t)win_y || y > (int32_t)(win_y + win_height)) {
        return false;  // Click outside window
    }
    
    // Close button (red X)
    if (x >= (int32_t)(win_x + win_width - 42) && x <= (int32_t)(win_x + win_width - 5) &&
        y >= (int32_t)(win_y + 5) && y <= (int32_t)(win_y + 32)) {
        browser.visible = false;
        return true;
    }
    
    // Maximize button (green square)
    if (x >= (int32_t)(win_x + win_width - 84) && x <= (int32_t)(win_x + win_width - 47) &&
        y >= (int32_t)(win_y + 5) && y <= (int32_t)(win_y + 32)) {
        // TODO: Implement maximize functionality
        // For now, just return
        return true;
    }
    
    // Minimize button (yellow line)
    if (x >= (int32_t)(win_x + win_width - 126) && x <= (int32_t)(win_x + win_width - 89) &&
        y >= (int32_t)(win_y + 5) && y <= (int32_t)(win_y + 32)) {
        browser.visible = false;
        return true;
    }
    
    // File list clicks
    uint32_t list_y = win_y + 85;
    uint32_t visible_count = (win_height - 100) / 35;
    
    for (uint32_t i = browser.scroll_offset; 
         i < browser.entry_count && i < browser.scroll_offset + visible_count; 
         i++) {
        uint32_t entry_y = list_y + ((i - browser.scroll_offset) * 35);
        
        if (x >= win_x + 10 && x <= win_x + 710 &&
            y >= entry_y && y <= entry_y + 30) {
            
            file_entry_t* entry = &browser.entries[i];
            
            if (entry->is_directory) {
                // Navigate to directory
                file_browser_open_path(entry->name);
            }
            return true;
        }
    }
    
    return true;  // Click was within window bounds
}

/*
 * Handle keyboard
 */
void file_browser_handle_key(char c) {
    if (!browser.visible) return;
    
    // Arrow key navigation (would be implemented with scancodes)
    // For now, simple keyboard shortcut
    if (c == 27) {  // ESC
        file_browser_hide();
    }
}
