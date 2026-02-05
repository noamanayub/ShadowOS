/*
 * SHADOW OS ELF64 LOADER IMPLEMENTATION
 * =====================================
 */

#include "elf64.h"
#include "../mem/memory.h"

/*
 * Validate ELF file
 * SIMPLE: Check if file is actually an ELF64 executable
 */
bool elf64_validate(const void* elf_data) {
    const elf64_header_t* header = (const elf64_header_t*)elf_data;
    
    // Check magic number
    if (header->e_ident[0] != 0x7F ||
        header->e_ident[1] != 'E' ||
        header->e_ident[2] != 'L' ||
        header->e_ident[3] != 'F') {
        return false;
    }
    
    // Check 64-bit
    if (header->e_ident[4] != ELFCLASS64) {
        return false;
    }
    
    // Check little endian
    if (header->e_ident[5] != ELFDATA2LSB) {
        return false;
    }
    
    // Check executable type
    if (header->e_type != ET_EXEC) {
        return false;
    }
    
    // Check x86-64 architecture
    if (header->e_machine != EM_X86_64) {
        return false;
    }
    
    return true;
}

/*
 * Get entry point address
 * SIMPLE: Find where program execution should start
 */
uint64_t elf64_get_entry(const void* elf_data) {
    const elf64_header_t* header = (const elf64_header_t*)elf_data;
    return header->e_entry;
}

/*
 * Load ELF file into memory
 * SIMPLE: Unpack the program and prepare it to run
 */
bool elf64_load(const void* elf_data, uint64_t* entry_point) {
    // Validate first
    if (!elf64_validate(elf_data)) {
        return false;
    }
    
    const elf64_header_t* header = (const elf64_header_t*)elf_data;
    const uint8_t* elf_bytes = (const uint8_t*)elf_data;
    
    // Get program headers
    const elf64_program_header_t* ph = (const elf64_program_header_t*)(elf_bytes + header->e_phoff);
    
    // Load each LOAD segment
    for (uint16_t i = 0; i < header->e_phnum; i++) {
        if (ph[i].p_type == PT_LOAD) {
            // Allocate memory for segment
            uint8_t* segment_mem = (uint8_t*)ph[i].p_vaddr;
            
            // In a real implementation with paging, we'd map pages here
            // For now, we'll just copy to the virtual address (identity mapped)
            
            // Copy segment data from file
            const uint8_t* segment_data = elf_bytes + ph[i].p_offset;
            for (uint64_t j = 0; j < ph[i].p_filesz; j++) {
                segment_mem[j] = segment_data[j];
            }
            
            // Zero out remaining memory (BSS section)
            for (uint64_t j = ph[i].p_filesz; j < ph[i].p_memsz; j++) {
                segment_mem[j] = 0;
            }
        }
    }
    
    // Return entry point
    *entry_point = header->e_entry;
    
    return true;
}
