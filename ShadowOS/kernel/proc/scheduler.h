/*
 * SHADOW OS PROCESS SCHEDULER
 * ===========================
 * SIMPLE EXPLANATION: The scheduler is like a traffic cop for tasks.
 * It decides which process gets to run on the CPU and for how long.
 * This enables multitasking - multiple programs appearing to run at once.
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "../types.h"

// Forward declarations
struct sandbox_context;
struct app_profile;

// Process states
typedef enum {
    PROCESS_READY,      // Ready to run
    PROCESS_RUNNING,    // Currently running
    PROCESS_BLOCKED,    // Waiting for I/O
    PROCESS_TERMINATED  // Finished
} process_state_t;

// Process Control Block (PCB)
typedef struct process {
    uint64_t pid;                 // Process ID
    char name[32];                // Process name
    process_state_t state;        // Current state
    
    // Saved registers (for context switching)
    uint64_t rax, rbx, rcx, rdx;
    uint64_t rsi, rdi, rbp, rsp;
    uint64_t r8, r9, r10, r11, r12, r13, r14, r15;
    uint64_t rip;                 // Instruction pointer
    uint64_t rflags;              // CPU flags
    
    // Memory management
    uint64_t* page_directory;     // Page table
    uint64_t heap_start;
    uint64_t heap_end;
    
    // Scheduling
    uint32_t priority;            // Priority level (higher = more important)
    uint64_t time_slice;          // Ticks remaining in current time slice
    uint64_t total_time;          // Total CPU time used
    
    // SECURITY FEATURES - NEW!
    struct sandbox_context* sandbox;    // Sandbox jail for this process
    struct app_profile* ai_profile;     // AI security profile
    char* sandbox_root;                 // Root directory path (namespace view)
    bool is_system_process;             // System processes bypass sandbox
    
    // Linked list
    struct process* next;
} process_t;

// Scheduler functions
void scheduler_init(void);
process_t* process_create(const char* name, void (*entry_point)(void), uint32_t priority);
void process_terminate(uint64_t pid);
void scheduler_run(void);
void scheduler_yield(void);
process_t* scheduler_get_current(void);
void scheduler_add_process(process_t* proc);

#endif
