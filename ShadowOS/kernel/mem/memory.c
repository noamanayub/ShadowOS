/*
 * SHADOW OS MEMORY ALLOCATOR IMPLEMENTATION
 * =========================================
 * SIMPLE EXPLANATION: This manages the heap (free memory pool)
 * Think of it like a parking lot manager - assigns spaces when requested,
 * marks them free when released, and can combine adjacent free spaces.
 */

#include "memory.h"

// Heap metadata
static mem_block_t* heap_start = NULL;
static size_t total_heap_size = 0;
static size_t used_memory = 0;

// Minimum block size to avoid fragmentation
#define MIN_BLOCK_SIZE 32

/*
 * Initialize memory allocator
 * SIMPLE: Set up the parking lot (heap) for the first time
 */
void mem_init(void* heap_start_addr, size_t heap_size) {
    heap_start = (mem_block_t*)heap_start_addr;
    total_heap_size = heap_size;
    used_memory = 0;
    
    // Create initial free block spanning entire heap
    heap_start->size = heap_size - sizeof(mem_block_t);
    heap_start->is_free = true;
    heap_start->next = NULL;
}

/*
 * Find first free block that fits requested size
 * SIMPLE: Find first available parking space that's big enough
 */
static mem_block_t* find_free_block(size_t size) {
    mem_block_t* current = heap_start;
    
    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;  // No suitable block found
}

/*
 * Split a block if it's larger than needed
 * SIMPLE: If parking space is too big, divide it into two spaces
 */
static void split_block(mem_block_t* block, size_t size) {
    // Only split if remainder is large enough to be useful
    if (block->size >= size + sizeof(mem_block_t) + MIN_BLOCK_SIZE) {
        mem_block_t* new_block = (mem_block_t*)((uint8_t*)block + sizeof(mem_block_t) + size);
        new_block->size = block->size - size - sizeof(mem_block_t);
        new_block->is_free = true;
        new_block->next = block->next;
        
        block->size = size;
        block->next = new_block;
    }
}

/*
 * Merge adjacent free blocks (coalescing)
 * SIMPLE: Combine adjacent empty parking spaces into one big space
 */
static void merge_free_blocks(void) {
    mem_block_t* current = heap_start;
    
    while (current != NULL && current->next != NULL) {
        if (current->is_free && current->next->is_free) {
            // Merge current with next
            current->size += sizeof(mem_block_t) + current->next->size;
            current->next = current->next->next;
        } else {
            current = current->next;
        }
    }
}

/*
 * Allocate memory (kernel malloc)
 * SIMPLE: Reserve a parking space of requested size
 * RETURNS: Pointer to usable memory, or NULL if out of memory
 */
void* kmalloc(size_t size) {
    if (size == 0) {
        return NULL;
    }
    
    // Align size to 8 bytes for performance
    size = (size + 7) & ~7;
    
    // Find suitable free block
    mem_block_t* block = find_free_block(size);
    if (block == NULL) {
        return NULL;  // Out of memory!
    }
    
    // Split block if too large
    split_block(block, size);
    
    // Mark block as used
    block->is_free = false;
    used_memory += block->size + sizeof(mem_block_t);
    
    // Return pointer to usable memory (after header)
    return (void*)((uint8_t*)block + sizeof(mem_block_t));
}

/*
 * Free memory (kernel free)
 * SIMPLE: Mark parking space as available again
 */
void kfree(void* ptr) {
    if (ptr == NULL) {
        return;
    }
    
    // Get block header (it's just before the user pointer)
    mem_block_t* block = (mem_block_t*)((uint8_t*)ptr - sizeof(mem_block_t));
    
    // Mark as free
    block->is_free = true;
    used_memory -= block->size + sizeof(mem_block_t);
    
    // Merge adjacent free blocks to reduce fragmentation
    merge_free_blocks();
}

/*
 * Reallocate memory (kernel realloc)
 * SIMPLE: Move to a bigger/smaller parking space if needed
 */
void* krealloc(void* ptr, size_t size) {
    if (ptr == NULL) {
        return kmalloc(size);
    }
    
    if (size == 0) {
        kfree(ptr);
        return NULL;
    }
    
    // Get current block
    mem_block_t* block = (mem_block_t*)((uint8_t*)ptr - sizeof(mem_block_t));
    
    // If new size fits in current block, just return same pointer
    if (block->size >= size) {
        return ptr;
    }
    
    // Allocate new larger block
    void* new_ptr = kmalloc(size);
    if (new_ptr == NULL) {
        return NULL;
    }
    
    // Copy data to new block
    uint8_t* src = (uint8_t*)ptr;
    uint8_t* dst = (uint8_t*)new_ptr;
    for (size_t i = 0; i < block->size && i < size; i++) {
        dst[i] = src[i];
    }
    
    // Free old block
    kfree(ptr);
    
    return new_ptr;
}

/*
 * Print memory statistics (for debugging)
 * SIMPLE: Show how much parking space is used vs available
 */
void mem_print_stats(void) {
    size_t free_memory = total_heap_size - used_memory;
    size_t free_blocks = 0;
    size_t used_blocks = 0;
    
    mem_block_t* current = heap_start;
    while (current != NULL) {
        if (current->is_free) {
            free_blocks++;
        } else {
            used_blocks++;
        }
        current = current->next;
    }
    
    // Stats are now available to be printed by caller
    // (actual printing requires framebuffer which we'll add later)
}
