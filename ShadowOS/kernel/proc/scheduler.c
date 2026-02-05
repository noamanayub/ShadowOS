/*
 * SHADOW OS SCHEDULER IMPLEMENTATION
 * ==================================
 * Implements round-robin scheduling with priorities
 */

#include "scheduler.h"
#include "../mem/memory.h"
#include "../int/timer.h"

// Process queue (circular linked list)
static process_t* process_queue_head = NULL;
static process_t* current_process = NULL;

// Next PID to assign
static uint64_t next_pid = 1;

// Time slice for each process (in timer ticks)
#define DEFAULT_TIME_SLICE 10

/*
 * Initialize scheduler
 * SIMPLE: Set up the task traffic cop
 */
void scheduler_init(void) {
    process_queue_head = NULL;
    current_process = NULL;
    next_pid = 1;
}

/*
 * Create new process
 * SIMPLE: Add new car to the traffic system
 */
process_t* process_create(const char* name, void (*entry_point)(void), uint32_t priority) {
    // Allocate process control block
    process_t* proc = (process_t*)kmalloc(sizeof(process_t));
    if (proc == NULL) {
        return NULL;
    }
    
    // Initialize process
    proc->pid = next_pid++;
    proc->state = PROCESS_READY;
    proc->priority = priority;
    proc->time_slice = DEFAULT_TIME_SLICE;
    proc->total_time = 0;
    
    // Copy name
    int i = 0;
    while (name[i] && i < 31) {
        proc->name[i] = name[i];
        i++;
    }
    proc->name[i] = '\0';
    
    // Initialize registers
    proc->rax = proc->rbx = proc->rcx = proc->rdx = 0;
    proc->rsi = proc->rdi = proc->rbp = 0;
    proc->r8 = proc->r9 = proc->r10 = proc->r11 = 0;
    proc->r12 = proc->r13 = proc->r14 = proc->r15 = 0;
    proc->rip = (uint64_t)entry_point;
    proc->rflags = 0x202;  // Interrupts enabled
    
    // Allocate stack (4KB)
    proc->rsp = (uint64_t)kmalloc(4096) + 4096;  // Stack grows down
    
    // Memory management (simplified - no paging for now)
    proc->page_directory = NULL;
    proc->heap_start = 0;
    proc->heap_end = 0;
    
    proc->next = NULL;
    
    // Add to process queue
    scheduler_add_process(proc);
    
    return proc;
}

/*
 * Add process to scheduler queue
 * SIMPLE: Add car to traffic flow
 */
void scheduler_add_process(process_t* proc) {
    if (process_queue_head == NULL) {
        // First process
        process_queue_head = proc;
        proc->next = proc;  // Circular
    } else {
        // Find last process
        process_t* last = process_queue_head;
        while (last->next != process_queue_head) {
            last = last->next;
        }
        
        // Add to end
        last->next = proc;
        proc->next = process_queue_head;
    }
}

/*
 * Get current running process
 */
process_t* scheduler_get_current(void) {
    return current_process;
}

/*
 * Context switch - save current process state and load next
 * SIMPLE: Park current car and let next car go
 */
static void context_switch(process_t* old_proc, process_t* new_proc) {
    if (old_proc != NULL) {
        // Save current process registers
        __asm__ volatile(
            "mov %%rax, %0\n"
            "mov %%rbx, %1\n"
            "mov %%rcx, %2\n"
            "mov %%rdx, %3\n"
            "mov %%rsi, %4\n"
            "mov %%rdi, %5\n"
            "mov %%rbp, %6\n"
            "mov %%rsp, %7\n"
            "mov %%r8, %8\n"
            "mov %%r9, %9\n"
            "mov %%r10, %10\n"
            "mov %%r11, %11\n"
            "mov %%r12, %12\n"
            "mov %%r13, %13\n"
            "mov %%r14, %14\n"
            "mov %%r15, %15\n"
            : "=m"(old_proc->rax), "=m"(old_proc->rbx), "=m"(old_proc->rcx), "=m"(old_proc->rdx),
              "=m"(old_proc->rsi), "=m"(old_proc->rdi), "=m"(old_proc->rbp), "=m"(old_proc->rsp),
              "=m"(old_proc->r8), "=m"(old_proc->r9), "=m"(old_proc->r10), "=m"(old_proc->r11),
              "=m"(old_proc->r12), "=m"(old_proc->r13), "=m"(old_proc->r14), "=m"(old_proc->r15)
        );
        
        old_proc->state = PROCESS_READY;
    }
    
    // Load new process state
    new_proc->state = PROCESS_RUNNING;
    current_process = new_proc;
    
    __asm__ volatile(
        "mov %0, %%rax\n"
        "mov %1, %%rbx\n"
        "mov %2, %%rcx\n"
        "mov %3, %%rdx\n"
        "mov %4, %%rsi\n"
        "mov %5, %%rdi\n"
        "mov %6, %%rbp\n"
        "mov %7, %%rsp\n"
        "mov %8, %%r8\n"
        "mov %9, %%r9\n"
        "mov %10, %%r10\n"
        "mov %11, %%r11\n"
        "mov %12, %%r12\n"
        "mov %13, %%r13\n"
        "mov %14, %%r14\n"
        "mov %15, %%r15\n"
        : : "m"(new_proc->rax), "m"(new_proc->rbx), "m"(new_proc->rcx), "m"(new_proc->rdx),
            "m"(new_proc->rsi), "m"(new_proc->rdi), "m"(new_proc->rbp), "m"(new_proc->rsp),
            "m"(new_proc->r8), "m"(new_proc->r9), "m"(new_proc->r10), "m"(new_proc->r11),
            "m"(new_proc->r12), "m"(new_proc->r13), "m"(new_proc->r14), "m"(new_proc->r15)
    );
}

/*
 * Schedule next process (round-robin)
 * SIMPLE: Pick next car to let through intersection
 */
void scheduler_run(void) {
    if (process_queue_head == NULL) {
        return;  // No processes to run
    }
    
    // Get next process
    process_t* next_proc = (current_process == NULL) ? process_queue_head : current_process->next;
    
    // Skip terminated processes
    while (next_proc->state == PROCESS_TERMINATED) {
        next_proc = next_proc->next;
        if (next_proc == current_process) {
            return;  // All processes terminated
        }
    }
    
    // Reset time slice
    next_proc->time_slice = DEFAULT_TIME_SLICE;
    
    // Context switch
    context_switch(current_process, next_proc);
}

/*
 * Voluntarily give up CPU
 * SIMPLE: Current car says "I'm done, next please"
 */
void scheduler_yield(void) {
    scheduler_run();
}

/*
 * Terminate process
 * SIMPLE: Remove car from traffic system
 */
void process_terminate(uint64_t pid) {
    process_t* proc = process_queue_head;
    
    if (proc == NULL) {
        return;
    }
    
    do {
        if (proc->pid == pid) {
            proc->state = PROCESS_TERMINATED;
            
            // Free resources
            if (proc->rsp != 0) {
                kfree((void*)(proc->rsp - 4096));  // Free stack
            }
            
            // If it's current process, switch to next
            if (proc == current_process) {
                scheduler_run();
            }
            
            return;
        }
        proc = proc->next;
    } while (proc != process_queue_head);
}
