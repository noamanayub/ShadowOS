/* kernel.c - Minimal Multiboot2 64-bit kernel with framebuffer graphics test
 * Freestanding C implementation for Shadow OS
 */

#include <stdint.h>
#include <stddef.h>
#include "../drivers/video/framebuffer.h"
#include "../drivers/mouse/mouse.h"
#include "../os/boot/splash.h"
#include "../os/gui/gui.h"
#include "../os/gui/icons.h"
#include "int/idt.h"
#include "int/pic.h"
#include "int/timer.h"
#include "int/timer.h"

// Multiboot2 Constants
#define MULTIBOOT2_MAGIC 0x36D76289

// Multiboot2 Tag Types
#define MULTIBOOT_TAG_TYPE_END              0
#define MULTIBOOT_TAG_TYPE_FRAMEBUFFER      8

// Multiboot2 Tag Structure
struct multiboot_tag {
    uint32_t type;
    uint32_t size;
};

// Multiboot2 Framebuffer Tag
struct multiboot_tag_framebuffer {
    uint32_t type;
    uint32_t size;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t  framebuffer_bpp;
    uint8_t  framebuffer_type;
    uint8_t  reserved;
};

// Framebuffer Information (global)
static uint32_t *framebuffer = NULL;
static uint32_t fb_width = 0;
static uint32_t fb_height = 0;
static uint32_t fb_pitch = 0;
static uint32_t fb_bpp = 0;

// ----------------------------------------------------------------------------
// Serial Port Functions (for debugging)
// ----------------------------------------------------------------------------
#define SERIAL_PORT 0x3F8

static void serial_init(void) {
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x00), "Nd"((uint16_t)(SERIAL_PORT + 1)));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x80), "Nd"((uint16_t)(SERIAL_PORT + 3)));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x03), "Nd"((uint16_t)(SERIAL_PORT + 0)));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x00), "Nd"((uint16_t)(SERIAL_PORT + 1)));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x03), "Nd"((uint16_t)(SERIAL_PORT + 3)));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0xC7), "Nd"((uint16_t)(SERIAL_PORT + 2)));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x0B), "Nd"((uint16_t)(SERIAL_PORT + 4)));
}

static void serial_write_char(char c) {
    __asm__ volatile("outb %0, %1" : : "a"(c), "Nd"((uint16_t)SERIAL_PORT));
}

static void serial_write(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        serial_write_char(str[i]);
    }
}

// ----------------------------------------------------------------------------
// VGA Text Mode Functions (for error display)
// ----------------------------------------------------------------------------
static void vga_write(const char *str) {
    volatile uint16_t *vga = (volatile uint16_t *)0xB8000;
    for (int i = 0; str[i] != '\0'; i++) {
        vga[i] = (uint16_t)str[i] | 0x0F00;  // White on black
    }
}

static void vga_error(const char *msg) {
    volatile uint16_t *vga = (volatile uint16_t *)0xB8000;
    for (int i = 0; msg[i] != '\0'; i++) {
        vga[i] = (uint16_t)msg[i] | 0x4F00;  // White on red
    }
}

// ----------------------------------------------------------------------------
// Halt Function
// ----------------------------------------------------------------------------
static void halt(void) {
    while (1) {
        __asm__ volatile("cli; hlt");
    }
}

// ----------------------------------------------------------------------------
// Parse Multiboot2 Information Structure
// ----------------------------------------------------------------------------
static void parse_multiboot(uint64_t addr) {
    // First 8 bytes: total_size (4 bytes) + reserved (4 bytes)
    uint32_t total_size = *(uint32_t *)addr;
    uint8_t *tag_ptr = (uint8_t *)(addr + 8);
    uint8_t *end = (uint8_t *)(addr + total_size);

    // Iterate through tags
    while (tag_ptr < end) {
        struct multiboot_tag *tag = (struct multiboot_tag *)tag_ptr;

        // End tag found
        if (tag->type == MULTIBOOT_TAG_TYPE_END) {
            break;
        }

        // Framebuffer tag found
        if (tag->type == MULTIBOOT_TAG_TYPE_FRAMEBUFFER) {
            struct multiboot_tag_framebuffer *fb_tag = 
                (struct multiboot_tag_framebuffer *)tag;

            framebuffer = (uint32_t *)fb_tag->framebuffer_addr;
            fb_width = fb_tag->framebuffer_width;
            fb_height = fb_tag->framebuffer_height;
            fb_pitch = fb_tag->framebuffer_pitch;
            fb_bpp = fb_tag->framebuffer_bpp;
        }

        // Move to next tag (aligned to 8 bytes)
        uint32_t tag_size = tag->size;
        tag_ptr += ((tag_size + 7) & ~7);  // Round up to 8-byte boundary
    }
}

// ----------------------------------------------------------------------------
// Draw Pixel Function
// ----------------------------------------------------------------------------
static void draw_pixel(uint32_t x, uint32_t y, uint32_t color) {
    if (x >= fb_width || y >= fb_height) {
        return;
    }

    // Calculate pixel address: framebuffer + y * pitch + x * (bpp / 8)
    uint32_t bytes_per_pixel = fb_bpp / 8;
    uint32_t *pixel = (uint32_t *)((uint8_t *)framebuffer + y * fb_pitch + x * bytes_per_pixel);
    *pixel = color;
}

// ----------------------------------------------------------------------------
// Draw Rectangle Function
// ----------------------------------------------------------------------------
static void draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color) {
    for (uint32_t dy = 0; dy < height; dy++) {
        for (uint32_t dx = 0; dx < width; dx++) {
            draw_pixel(x + dx, y + dy, color);
        }
    }
}

// ----------------------------------------------------------------------------
// Kernel Entry Point
// ----------------------------------------------------------------------------
void kernel_main(uint64_t magic, uint64_t addr) {
    // Initialize serial port (keep for emergency debugging)
    serial_init();
    
    // Validate Multiboot2 magic number
    if (magic != MULTIBOOT2_MAGIC) {
        vga_error("MB2 ERR");
        halt();
    }

    // Parse Multiboot2 information structure
    parse_multiboot(addr);

    // Verify framebuffer was initialized
    if (framebuffer == NULL) {
        vga_error("NO FB");
        halt();
    }

    // Initialize framebuffer driver with parsed info
    fb_init((uint64_t)framebuffer, fb_width, fb_height, fb_pitch, fb_bpp);
    
    // Show boot splash screen with animation
    splash_init();
    splash_show();
    
    // Show loading progress
    splash_progress(33, "Initializing...");
    for (volatile int i = 0; i < 50000000; i++);  // Delay
    
    splash_progress(66, "Loading GUI...");
    for (volatile int i = 0; i < 50000000; i++);  // Delay
    
    // Initialize interrupt system
    pic_init();
    idt_init();
    
    // Initialize timer at 1000Hz for smooth frame timing
    timer_init(1000);
    
    // Initialize timer at 1000Hz for 120fps timing
    timer_init(1000);
    
    // Register mouse handler for IRQ12
    register_interrupt_handler(44, mouse_handler);  // IRQ12 = INT 44
    pic_unmask_irq(12);  // Enable mouse interrupts
    
    // Initialize mouse driver
    mouse_init();
    
    // Initialize GUI system
    gui_init();
    
    splash_progress(100, "Starting...");
    for (volatile int i = 0; i < 30000000; i++);  // Delay
    
    // Draw the complete desktop (background, icons, taskbar, windows)
    gui_draw();

    // Enable interrupts
    __asm__ volatile("sti");
    
    // Main event loop - PS/2 mouse driven with double-click
    mouse_state_t* mouse = mouse_get_state();
    bool prev_left = false;
    int32_t prev_x = mouse->x;
    int32_t prev_y = mouse->y;
    
    // Double-click detection
    uint32_t last_click_time = 0;
    uint32_t click_timer = 0;
    int32_t last_click_x = 0;
    int32_t last_click_y = 0;
    bool double_click_enabled = true;
    
    // Frame timing for 120fps
    uint64_t last_frame_time = timer_get_ticks();
    const uint64_t FRAME_INTERVAL = 1000 / 120;  // ~8ms per frame for 120fps
    
    gui_draw();  // Initial draw
    
    while (1) {
        uint64_t current_time = timer_get_ticks();
        click_timer++;
        
        // Check if mouse position changed
        if (mouse->x != prev_x || mouse->y != prev_y) {
            // Redraw only cursor area for smooth movement
            gui_redraw_cursor_only(prev_x, prev_y);
            prev_x = mouse->x;
            prev_y = mouse->y;
        }
        
        // Check for mouse button click (double-click detection)
        if (mouse->left_button && !prev_left) {
            // Mouse button was just pressed
            int32_t dx = mouse->x - last_click_x;
            int32_t dy = mouse->y - last_click_y;
            
            // Check if this is a double-click (within 500ms and 10 pixels)
            if (double_click_enabled && 
                (click_timer - last_click_time) < 500 &&
                dx * dx + dy * dy < 100) {
                // Double-click detected!
                icons_handle_click(mouse->x, mouse->y);
                double_click_enabled = false;  // Prevent triple-click
                last_click_time = 0;
            } else {
                // First click - handle GUI clicks (taskbar, start menu, window controls)
                gui_update();
                last_click_time = click_timer;
                last_click_x = mouse->x;
                last_click_y = mouse->y;
                double_click_enabled = true;
            }
            gui_draw();  // Full redraw on click
        }
        prev_left = mouse->left_button;
        
        // Frame limiting to prevent CPU overuse
        if ((current_time - last_frame_time) >= FRAME_INTERVAL) {
            last_frame_time = current_time;
        }
        
        // Yield CPU
        __asm__ volatile("hlt");
    }
    
    halt();
}
