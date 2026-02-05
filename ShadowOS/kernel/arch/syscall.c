/*
 * SHADOW OS SYSTEM CALL IMPLEMENTATION
 * ====================================
 */

#include "syscall.h"
#include "../int/idt.h"

// Maximum number of system calls
#define MAX_SYSCALLS 256

// System call table
static syscall_handler_t syscall_table[MAX_SYSCALLS];

/*
 * Default system call handler (unimplemented)
 */
static int64_t syscall_default(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5) {
    return -1;  // Error: not implemented
}

/*
 * System call interrupt handler
 * SIMPLE: This is called when a program makes a system call
 * RAX = syscall number
 * RDI, RSI, RDX, R10, R8, R9 = arguments
 */
static void syscall_interrupt_handler(void) {
    uint64_t syscall_num, arg1, arg2, arg3, arg4, arg5;
    
    // Get syscall number and arguments from registers
    __asm__ volatile(
        "mov %%rax, %0\n"
        "mov %%rdi, %1\n"
        "mov %%rsi, %2\n"
        "mov %%rdx, %3\n"
        "mov %%r10, %4\n"
        "mov %%r8, %5\n"
        : "=r"(syscall_num), "=r"(arg1), "=r"(arg2), "=r"(arg3), "=r"(arg4), "=r"(arg5)
    );
    
    // Dispatch to handler
    int64_t result = syscall_dispatch(syscall_num, arg1, arg2, arg3, arg4, arg5);
    
    // Return result in RAX
    __asm__ volatile("mov %0, %%rax" : : "r"(result));
}

/*
 * Initialize system call interface
 * SIMPLE: Set up the phone line for system calls
 */
void syscall_init(void) {
    // Initialize all syscalls to default handler
    for (int i = 0; i < MAX_SYSCALLS; i++) {
        syscall_table[i] = syscall_default;
    }
    
    // Register syscall interrupt (INT 0x80 - traditional Unix syscall)
    register_interrupt_handler(0x80, syscall_interrupt_handler);
}

/*
 * Register a system call handler
 * SIMPLE: Add an entry to the syscall phone book
 */
void syscall_register(uint32_t num, syscall_handler_t handler) {
    if (num < MAX_SYSCALLS) {
        syscall_table[num] = handler;
    }
}

/*
 * Dispatch system call to appropriate handler
 * SIMPLE: Look up syscall in table and call it
 */
int64_t syscall_dispatch(uint64_t syscall_num, uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5) {
    if (syscall_num >= MAX_SYSCALLS) {
        return -1;  // Invalid syscall number
    }
    
    return syscall_table[syscall_num](arg1, arg2, arg3, arg4, arg5);
}

/*
 * Example system call implementations
 */

// SYS_EXIT - Terminate current process
static int64_t sys_exit(uint64_t exit_code, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5) {
    // In full implementation, this would terminate the current process
    // For now, just hang
    __asm__ volatile("cli; hlt");
    return 0;
}

// SYS_WRITE - Write to file descriptor
// For now, we'll implement this to write to screen when framebuffer is ready
static int64_t sys_write(uint64_t fd, uint64_t buf, uint64_t count, uint64_t arg4, uint64_t arg5) {
    // TODO: Implement when framebuffer/terminal is ready
    return count;  // Pretend we wrote everything
}

// SYS_GETPID - Get process ID
static int64_t sys_getpid(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5) {
    return 1;  // Always return PID 1 for now
}

/*
 * Register basic system calls
 */
void syscall_register_defaults(void) {
    syscall_register(SYS_EXIT, sys_exit);
    syscall_register(SYS_WRITE, sys_write);
    syscall_register(SYS_GETPID, sys_getpid);
}
