#ifndef MULTIBOOT2_H
#define MULTIBOOT2_H

#include "types.h"

#define MULTIBOOT2_MAGIC 0x36d76289

// Multiboot2 tag types
#define MULTIBOOT_TAG_TYPE_END                0
#define MULTIBOOT_TAG_TYPE_CMDLINE            1
#define MULTIBOOT_TAG_TYPE_BOOT_LOADER_NAME   2
#define MULTIBOOT_TAG_TYPE_MODULE             3
#define MULTIBOOT_TAG_TYPE_BASIC_MEMINFO      4
#define MULTIBOOT_TAG_TYPE_BOOTDEV            5
#define MULTIBOOT_TAG_TYPE_MMAP               6
#define MULTIBOOT_TAG_TYPE_VBE                7
#define MULTIBOOT_TAG_TYPE_FRAMEBUFFER        8
#define MULTIBOOT_TAG_TYPE_ELF_SECTIONS       9
#define MULTIBOOT_TAG_TYPE_APM                10
#define MULTIBOOT_TAG_TYPE_EFI32              11
#define MULTIBOOT_TAG_TYPE_EFI64              12
#define MULTIBOOT_TAG_TYPE_SMBIOS             13
#define MULTIBOOT_TAG_TYPE_ACPI_OLD           14
#define MULTIBOOT_TAG_TYPE_ACPI_NEW           15
#define MULTIBOOT_TAG_TYPE_NETWORK            16
#define MULTIBOOT_TAG_TYPE_EFI_MMAP           17
#define MULTIBOOT_TAG_TYPE_EFI_BS             18
#define MULTIBOOT_TAG_TYPE_EFI32_IH           19
#define MULTIBOOT_TAG_TYPE_EFI64_IH           20
#define MULTIBOOT_TAG_TYPE_LOAD_BASE_ADDR     21

// Base tag structure
struct multiboot_tag {
    uint32_t type;
    uint32_t size;
};

// Command line tag
struct multiboot_tag_string {
    uint32_t type;
    uint32_t size;
    char string[0];
};

// Framebuffer tag
struct multiboot_tag_framebuffer {
    uint32_t type;
    uint32_t size;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t framebuffer_bpp;
    uint8_t framebuffer_type;
    uint16_t reserved;
};

// Memory map entry
struct multiboot_mmap_entry {
    uint64_t addr;
    uint64_t len;
    uint32_t type;
    uint32_t zero;
} __attribute__((packed));

// Memory map tag
struct multiboot_tag_mmap {
    uint32_t type;
    uint32_t size;
    uint32_t entry_size;
    uint32_t entry_version;
    struct multiboot_mmap_entry entries[0];
};

// Helper function to iterate through tags
static inline struct multiboot_tag* multiboot_next_tag(struct multiboot_tag* tag) {
    uint8_t* tag_addr = (uint8_t*)tag;
    tag_addr += ((tag->size + 7) & ~7);  // Align to 8 bytes
    return (struct multiboot_tag*)tag_addr;
}

#endif
