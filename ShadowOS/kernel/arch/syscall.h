/*
 * SHADOW OS SYSTEM CALL INTERFACE
 * ===============================
 * SIMPLE EXPLANATION: System calls are like a phone line between user programs
 * and the kernel. Programs can't access hardware directly, so they call the
 * kernel through this interface to request services (open file, allocate memory, etc.)
 */

#ifndef SYSCALL_H
#define SYSCALL_H

#include "../types.h"

// System call numbers
#define SYS_EXIT        0
#define SYS_READ        1
#define SYS_WRITE       2
#define SYS_OPEN        3
#define SYS_CLOSE       4
#define SYS_BRK         5   // Memory allocation
#define SYS_GETPID      6
#define SYS_FORK        7
#define SYS_EXEC        8
#define SYS_WAIT        9
#define SYS_KILL        10

// System call handler type
typedef int64_t (*syscall_handler_t)(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5);

// Functions
void syscall_init(void);
void syscall_register(uint32_t num, syscall_handler_t handler);
int64_t syscall_dispatch(uint64_t syscall_num, uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5);

#endif
