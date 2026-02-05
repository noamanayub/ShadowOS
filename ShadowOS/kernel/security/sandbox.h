/*
 * SHADOW OS SANDBOX SECURITY SYSTEM
 * =================================
 * Implements folder-level sandboxing for all applications
 * Every process is confined to its designated directory
 */

#ifndef SANDBOX_H
#define SANDBOX_H

#include "../types.h"

// Maximum path length
#define MAX_PATH_LENGTH 4096
#define MAX_SANDBOX_PATH 512

// Sandbox permissions
typedef enum {
    SANDBOX_PERM_NONE       = 0x00,
    SANDBOX_PERM_READ       = 0x01,
    SANDBOX_PERM_WRITE      = 0x02,
    SANDBOX_PERM_EXECUTE    = 0x04,
    SANDBOX_PERM_NETWORK    = 0x08,
    SANDBOX_PERM_CAMERA     = 0x10,
    SANDBOX_PERM_MICROPHONE = 0x20,
    SANDBOX_PERM_FULL       = 0xFF
} sandbox_permissions_t;

// Sandbox context for each process
typedef struct sandbox_context {
    char sandbox_root[MAX_SANDBOX_PATH];   // Root directory for this process
    sandbox_permissions_t permissions;      // Allowed operations
    bool is_sandboxed;                     // Is sandboxing enabled?
    uint64_t access_violations;            // Count of attempted escapes
} sandbox_context_t;

// Sandbox API
void sandbox_init(void);
sandbox_context_t* sandbox_create(const char* root_path, sandbox_permissions_t perms);
void sandbox_destroy(sandbox_context_t* ctx);

// Path validation - prevents directory traversal attacks
bool sandbox_validate_path(sandbox_context_t* ctx, const char* requested_path, char* resolved_path);
bool sandbox_check_permission(sandbox_context_t* ctx, sandbox_permissions_t required_perm);

// Path manipulation utilities
bool path_normalize(const char* path, char* normalized);
bool path_is_absolute(const char* path);
bool path_contains_escape(const char* path);
const char* path_get_filename(const char* path);

#endif
