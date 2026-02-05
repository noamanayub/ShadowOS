/*
 * SHADOW OS MEMORY ALLOCATOR
 * ==========================
 * SIMPLE EXPLANATION: This is like a librarian managing books (memory blocks).
 * When you need memory, it finds a free block and gives it to you.
 * When you're done, you return it so others can use it.
 */

#ifndef MEMORY_H
#define MEMORY_H

#include "../types.h"

// Memory block header structure
typedef struct mem_block {
    size_t size;                  // Size of this block
    bool is_free;                 // Is this block available?
    struct mem_block* next;       // Next block in linked list
} mem_block_t;

// Memory manager functions
void mem_init(void* heap_start, size_t heap_size);
void* kmalloc(size_t size);
void kfree(void* ptr);
void* krealloc(void* ptr, size_t size);
void mem_print_stats(void);

#endif
