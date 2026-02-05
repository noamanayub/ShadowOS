/*
 * SHADOW OS SECURE SYSTEM CALL IMPLEMENTATION
 * ===========================================
 * The Security Gateway - All syscalls pass through here
 */

#include "syscall_security.h"
#include "../mem/memory.h"
// #include "../../os/gui/gui.h"  // For user prompts (TODO: implement)

// Global file descriptor table (simplified)
#define MAX_FILE_DESCRIPTORS 256
static file_descriptor_t fd_table[MAX_FILE_DESCRIPTORS];
static int next_fd = 3;  // 0=stdin, 1=stdout, 2=stderr

/*
 * Initialize secure syscall system
 */
void syscall_security_init(void) {
    // Initialize FD table
    for (int i = 0; i < MAX_FILE_DESCRIPTORS; i++) {
        fd_table[i].is_open = false;
        fd_table[i].fd = i;
    }
    
    // Mark standard streams as open
    fd_table[0].is_open = true;  // stdin
    fd_table[1].is_open = true;  // stdout
    fd_table[2].is_open = true;  // stderr
}

/*
 * Security check wrapper
 * SIMPLE: The main gate guard - checks ID before letting anyone through
 */
bool syscall_security_check(process_t* proc, syscall_type_t syscall, resource_type_t resource) {
    if (proc == NULL) return false;
    
    // System processes bypass security
    if (proc->is_system_process) {
        return true;
    }
    
    // Check sandbox permissions
    sandbox_permissions_t required_perm = SANDBOX_PERM_NONE;
    
    switch (resource) {
        case RESOURCE_FILE:
            required_perm = (syscall == SYSCALL_READ) ? SANDBOX_PERM_READ : SANDBOX_PERM_WRITE;
            break;
        case RESOURCE_NETWORK:
            required_perm = SANDBOX_PERM_NETWORK;
            break;
        case RESOURCE_CAMERA:
            required_perm = SANDBOX_PERM_CAMERA;
            break;
        case RESOURCE_MICROPHONE:
            required_perm = SANDBOX_PERM_MICROPHONE;
            break;
        default:
            break;
    }
    
    if (!sandbox_check_permission(proc->sandbox, required_perm)) {
        return false;  // Permission denied by sandbox
    }
    
    // Ask AI security agent
    if (proc->ai_profile != NULL) {
        decision_t decision = ai_security_evaluate(proc->pid, syscall, resource);
        
        switch (decision) {
            case DECISION_ALLOW:
                return true;
                
            case DECISION_DENY:
                return false;
                
            case DECISION_ASK_USER:
                // Prompt user
                char message[256];
                // Build message: "App 'Calculator' wants to access Camera. Allow?"
                return syscall_prompt_user(proc, message);
        }
    }
    
    return true;  // Default allow if no AI profile
}

/*
 * SYS_OPEN with security
 * SIMPLE: Open a file, but check the sandbox first
 */
int64_t sys_open_secure(process_t* proc, const char* path, uint32_t flags) {
    if (proc == NULL || path == NULL) {
        return -1;  // Invalid parameters
    }
    
    // Validate and resolve path through sandbox
    char resolved_path[MAX_PATH_LENGTH];
    if (!sandbox_validate_path(proc->sandbox, path, resolved_path)) {
        // SECURITY VIOLATION: Path escape attempt!
        return -1;  // Access denied
    }
    
    // Check with AI security agent
    if (!syscall_security_check(proc, SYSCALL_OPEN, RESOURCE_FILE)) {
        return -1;  // Blocked by security
    }
    
    // Find free file descriptor
    int fd = -1;
    for (int i = 3; i < MAX_FILE_DESCRIPTORS; i++) {
        if (!fd_table[i].is_open) {
            fd = i;
            break;
        }
    }
    
    if (fd == -1) {
        return -1;  // Too many open files
    }
    
    // Open the file (simplified - actual implementation would use VFS)
    fd_table[fd].is_open = true;
    fd_table[fd].flags = flags;
    fd_table[fd].position = 0;
    
    // Copy resolved path
    int i = 0;
    while (resolved_path[i] && i < MAX_PATH_LENGTH - 1) {
        fd_table[fd].path[i] = resolved_path[i];
        i++;
    }
    fd_table[fd].path[i] = '\0';
    
    // SUCCESS: File opened with security checks passed
    return fd;
}

/*
 * SYS_READ with security
 */
int64_t sys_read_secure(process_t* proc, int fd, void* buffer, size_t count) {
    if (proc == NULL || buffer == NULL) {
        return -1;
    }
    
    if (fd < 0 || fd >= MAX_FILE_DESCRIPTORS || !fd_table[fd].is_open) {
        return -1;  // Invalid FD
    }
    
    // Check security
    if (!syscall_security_check(proc, SYSCALL_READ, RESOURCE_FILE)) {
        return -1;
    }
    
    // TODO: Actual read implementation with VFS
    // For now, just return 0 (EOF)
    return 0;
}

/*
 * SYS_WRITE with security
 */
int64_t sys_write_secure(process_t* proc, int fd, const void* buffer, size_t count) {
    if (proc == NULL || buffer == NULL) {
        return -1;
    }
    
    if (fd < 0 || fd >= MAX_FILE_DESCRIPTORS || !fd_table[fd].is_open) {
        return -1;
    }
    
    // Check security
    if (!syscall_security_check(proc, SYSCALL_WRITE, RESOURCE_FILE)) {
        return -1;
    }
    
    // TODO: Actual write implementation with VFS
    // For now, just return count (success)
    return count;
}

/*
 * SYS_CLOSE with security
 */
int64_t sys_close_secure(process_t* proc, int fd) {
    if (proc == NULL) {
        return -1;
    }
    
    if (fd < 0 || fd >= MAX_FILE_DESCRIPTORS || !fd_table[fd].is_open) {
        return -1;
    }
    
    fd_table[fd].is_open = false;
    return 0;
}

/*
 * SYS_NETWORK with security
 * SIMPLE: Connect to network, but ask AI first
 */
int64_t sys_network_secure(process_t* proc, const char* host, uint16_t port) {
    if (proc == NULL || host == NULL) {
        return -1;
    }
    
    // Check security
    if (!syscall_security_check(proc, SYSCALL_NETWORK, RESOURCE_NETWORK)) {
        return -1;  // Blocked!
    }
    
    // TODO: Actual network implementation
    return 0;
}

/*
 * SYS_CAMERA with security
 * SIMPLE: Access camera, but AI checks if it makes sense
 */
int64_t sys_camera_secure(process_t* proc, uint32_t camera_id) {
    if (proc == NULL) {
        return -1;
    }
    
    // Check security (AI will likely block if app is "Calculator")
    if (!syscall_security_check(proc, SYSCALL_CAMERA, RESOURCE_CAMERA)) {
        return -1;  // BLOCKED - Calculator doesn't need camera!
    }
    
    // TODO: Actual camera implementation
    return 0;
}

/*
 * Prompt user for security decision
 * SIMPLE: Show a popup asking "Should Calculator access Camera?"
 */
bool syscall_prompt_user(process_t* proc, const char* message) {
    // TODO: Integrate with GUI system to show dialog
    // For now, return false (deny by default)
    
    // In real implementation:
    // 1. Pause process
    // 2. Show GUI dialog: "App 'X' wants to access Y. Allow?"
    // 3. Wait for user click
    // 4. Record user's decision for AI learning
    // 5. Resume process
    
    return false;
}

/*
 * EXAMPLE: How the syscall handler routes calls
 * This would be integrated into the existing syscall.c
 */
/*
int64_t syscall_handler_with_security(process_t* current_proc, uint64_t syscall_num, 
                                      uint64_t arg1, uint64_t arg2, uint64_t arg3) {
    switch (syscall_num) {
        case SYS_OPEN:
            return sys_open_secure(current_proc, (const char*)arg1, (uint32_t)arg2);
            
        case SYS_READ:
            return sys_read_secure(current_proc, (int)arg1, (void*)arg2, (size_t)arg3);
            
        case SYS_WRITE:
            return sys_write_secure(current_proc, (int)arg1, (const void*)arg2, (size_t)arg3);
            
        case SYS_CLOSE:
            return sys_close_secure(current_proc, (int)arg1);
            
        case SYS_NETWORK:
            return sys_network_secure(current_proc, (const char*)arg1, (uint16_t)arg2);
            
        case SYS_CAMERA:
            return sys_camera_secure(current_proc, (uint32_t)arg1);
            
        default:
            return -1;  // Unknown syscall
    }
}
*/
