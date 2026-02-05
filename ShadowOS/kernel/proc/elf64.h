/*
 * SHADOW OS ELF64 PROGRAM LOADER
 * ==============================
 * SIMPLE EXPLANATION: ELF (Executable and Linkable Format) is like a container
 * for programs. This loader reads ELF files and sets them up to run.
 * Think of it like unpacking a suitcase and arranging contents.
 */

#ifndef ELF64_H
#define ELF64_H

#include "../types.h"

// ELF magic number
#define ELF_MAGIC 0x464C457F  // "\x7FELF"

// ELF class
#define ELFCLASS32 1
#define ELFCLASS64 2

// ELF data encoding
#define ELFDATA2LSB 1  // Little endian
#define ELFDATA2MSB 2  // Big endian

// ELF type
#define ET_NONE 0  // No file type
#define ET_REL  1  // Relocatable file
#define ET_EXEC 2  // Executable file
#define ET_DYN  3  // Shared object file

// ELF machine
#define EM_X86_64 62  // AMD x86-64

// Program header types
#define PT_NULL    0
#define PT_LOAD    1  // Loadable segment
#define PT_DYNAMIC 2
#define PT_INTERP  3
#define PT_NOTE    4

// Program header flags
#define PF_X 0x1  // Execute
#define PF_W 0x2  // Write
#define PF_R 0x4  // Read

// ELF64 Header
typedef struct {
    uint8_t  e_ident[16];     // Magic number and other info
    uint16_t e_type;          // Object file type
    uint16_t e_machine;       // Architecture
    uint32_t e_version;       // Object file version
    uint64_t e_entry;         // Entry point virtual address
    uint64_t e_phoff;         // Program header table file offset
    uint64_t e_shoff;         // Section header table file offset
    uint32_t e_flags;         // Processor-specific flags
    uint16_t e_ehsize;        // ELF header size
    uint16_t e_phentsize;     // Program header table entry size
    uint16_t e_phnum;         // Program header table entry count
    uint16_t e_shentsize;     // Section header table entry size
    uint16_t e_shnum;         // Section header table entry count
    uint16_t e_shstrndx;      // Section header string table index
} __attribute__((packed)) elf64_header_t;

// ELF64 Program Header
typedef struct {
    uint32_t p_type;          // Segment type
    uint32_t p_flags;         // Segment flags
    uint64_t p_offset;        // Segment file offset
    uint64_t p_vaddr;         // Segment virtual address
    uint64_t p_paddr;         // Segment physical address
    uint64_t p_filesz;        // Segment size in file
    uint64_t p_memsz;         // Segment size in memory
    uint64_t p_align;         // Segment alignment
} __attribute__((packed)) elf64_program_header_t;

// Functions
bool elf64_validate(const void* elf_data);
bool elf64_load(const void* elf_data, uint64_t* entry_point);
uint64_t elf64_get_entry(const void* elf_data);

#endif
