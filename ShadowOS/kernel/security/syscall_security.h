/*
 * SHADOW OS SECURE SYSTEM CALL HANDLER
 * ====================================
 * Integrates Sandbox VFS Jail and AI Security Agent
 * Every system call goes through security checks
 */

#ifndef SYSCALL_SECURITY_H
#define SYSCALL_SECURITY_H

#include "../types.h"
#include "../security/sandbox.h"
#include "../security/ai_security.h"
#include "../proc/scheduler.h"

// System call numbers
#define SYS_EXIT       0
#define SYS_READ       1
#define SYS_WRITE      2
#define SYS_OPEN       3
#define SYS_CLOSE      4
#define SYS_EXEC       5
#define SYS_FORK       6
#define SYS_NETWORK    7
#define SYS_CAMERA     8
#define SYS_MICROPHONE 9

// File access modes
#define O_RDONLY  0x0001
#define O_WRONLY  0x0002
#define O_RDWR    0x0004
#define O_CREAT   0x0008

// File descriptor structure
typedef struct file_descriptor {
    int fd;
    char path[MAX_PATH_LENGTH];
    uint32_t flags;
    uint64_t position;
    bool is_open;
} file_descriptor_t;

// Initialize secure syscall system
void syscall_security_init(void);

// Core syscall implementations with security
int64_t sys_open_secure(process_t* proc, const char* path, uint32_t flags);
int64_t sys_read_secure(process_t* proc, int fd, void* buffer, size_t count);
int64_t sys_write_secure(process_t* proc, int fd, const void* buffer, size_t count);
int64_t sys_close_secure(process_t* proc, int fd);
int64_t sys_network_secure(process_t* proc, const char* host, uint16_t port);
int64_t sys_camera_secure(process_t* proc, uint32_t camera_id);

// Security check before syscall execution
bool syscall_security_check(process_t* proc, syscall_type_t syscall, resource_type_t resource);

// User prompt for ambiguous security decisions
bool syscall_prompt_user(process_t* proc, const char* message);

#endif
