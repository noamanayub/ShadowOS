/*
 * SHADOW OS SANDBOX IMPLEMENTATION
 * ================================
 * Virtual File System (VFS) Jail Implementation
 */

#include "sandbox.h"
#include "../mem/memory.h"

// String utility functions
static size_t str_len(const char* str) {
    size_t len = 0;
    while (str[len]) len++;
    return len;
}

static void str_copy(char* dst, const char* src, size_t max_len) {
    size_t i = 0;
    while (src[i] && i < max_len - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

static bool str_equal(const char* s1, const char* s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 == *s2;
}

static bool str_starts_with(const char* str, const char* prefix) {
    while (*prefix) {
        if (*str != *prefix) return false;
        str++;
        prefix++;
    }
    return true;
}

/*
 * Initialize sandbox subsystem
 */
void sandbox_init(void) {
    // Initialize any global sandbox structures
}

/*
 * Create a new sandbox context
 * SIMPLE: Creates a "jail cell" for a process
 */
sandbox_context_t* sandbox_create(const char* root_path, sandbox_permissions_t perms) {
    sandbox_context_t* ctx = (sandbox_context_t*)kmalloc(sizeof(sandbox_context_t));
    if (ctx == NULL) {
        return NULL;
    }
    
    // Copy and normalize the sandbox root path
    str_copy(ctx->sandbox_root, root_path, MAX_SANDBOX_PATH);
    
    // Ensure path ends with /
    size_t len = str_len(ctx->sandbox_root);
    if (len > 0 && ctx->sandbox_root[len - 1] != '/') {
        ctx->sandbox_root[len] = '/';
        ctx->sandbox_root[len + 1] = '\0';
    }
    
    ctx->permissions = perms;
    ctx->is_sandboxed = true;
    ctx->access_violations = 0;
    
    return ctx;
}

/*
 * Destroy sandbox context
 */
void sandbox_destroy(sandbox_context_t* ctx) {
    if (ctx != NULL) {
        kfree(ctx);
    }
}

/*
 * Check if path contains directory traversal attempts
 * SIMPLE: Detects "../" escape attempts
 */
bool path_contains_escape(const char* path) {
    for (size_t i = 0; path[i] != '\0'; i++) {
        // Check for "../" pattern
        if (path[i] == '.' && path[i + 1] == '.' && 
            (path[i + 2] == '/' || path[i + 2] == '\0')) {
            return true;
        }
        
        // Check for "/.." pattern
        if (i > 0 && path[i - 1] == '/' && path[i] == '.' && 
            path[i + 1] == '.' && (path[i + 2] == '/' || path[i + 2] == '\0')) {
            return true;
        }
    }
    return false;
}

/*
 * Normalize a path (remove redundant slashes, resolve dots)
 * SIMPLE: Clean up messy paths like "/home//user/./file"
 */
bool path_normalize(const char* path, char* normalized) {
    char* segments[128];  // Max 128 path segments
    int segment_count = 0;
    
    char temp[MAX_PATH_LENGTH];
    str_copy(temp, path, MAX_PATH_LENGTH);
    
    // Split path into segments
    char* current = temp;
    char* segment_start = temp;
    
    for (size_t i = 0; temp[i] != '\0'; i++) {
        if (temp[i] == '/') {
            temp[i] = '\0';
            
            if (segment_start[0] != '\0') {
                if (str_equal(segment_start, "..")) {
                    // Go up one level (remove last segment)
                    if (segment_count > 0) {
                        segment_count--;
                    }
                } else if (!str_equal(segment_start, ".")) {
                    // Add segment (ignore ".")
                    segments[segment_count++] = segment_start;
                }
            }
            
            segment_start = &temp[i + 1];
        }
    }
    
    // Handle last segment
    if (segment_start[0] != '\0' && !str_equal(segment_start, ".")) {
        if (str_equal(segment_start, "..")) {
            if (segment_count > 0) {
                segment_count--;
            }
        } else {
            segments[segment_count++] = segment_start;
        }
    }
    
    // Build normalized path
    normalized[0] = '/';
    normalized[1] = '\0';
    size_t pos = 1;
    
    for (int i = 0; i < segment_count; i++) {
        size_t seg_len = str_len(segments[i]);
        if (pos + seg_len + 1 >= MAX_PATH_LENGTH) {
            return false;  // Path too long
        }
        
        str_copy(&normalized[pos], segments[i], MAX_PATH_LENGTH - pos);
        pos += seg_len;
        
        if (i < segment_count - 1) {
            normalized[pos++] = '/';
        }
    }
    
    normalized[pos] = '\0';
    return true;
}

/*
 * Validate path against sandbox and resolve to real path
 * SIMPLE: The core security function - checks if access is allowed
 */
bool sandbox_validate_path(sandbox_context_t* ctx, const char* requested_path, char* resolved_path) {
    if (ctx == NULL || !ctx->is_sandboxed) {
        // Not sandboxed - allow any path (for kernel processes)
        str_copy(resolved_path, requested_path, MAX_PATH_LENGTH);
        return true;
    }
    
    // First, check for obvious escape attempts
    if (path_contains_escape(requested_path)) {
        ctx->access_violations++;
        return false;
    }
    
    // Normalize the requested path
    char normalized[MAX_PATH_LENGTH];
    if (!path_normalize(requested_path, normalized)) {
        ctx->access_violations++;
        return false;
    }
    
    // Build the full path: sandbox_root + normalized_path
    size_t root_len = str_len(ctx->sandbox_root);
    size_t norm_len = str_len(normalized);
    
    if (root_len + norm_len >= MAX_PATH_LENGTH) {
        return false;  // Path too long
    }
    
    // Copy sandbox root
    str_copy(resolved_path, ctx->sandbox_root, MAX_PATH_LENGTH);
    
    // Append normalized path (skip leading / if present)
    const char* append_path = (normalized[0] == '/') ? &normalized[1] : normalized;
    str_copy(&resolved_path[root_len], append_path, MAX_PATH_LENGTH - root_len);
    
    // Final security check: ensure resolved path still starts with sandbox root
    if (!str_starts_with(resolved_path, ctx->sandbox_root)) {
        ctx->access_violations++;
        return false;
    }
    
    return true;
}

/*
 * Check if process has required permission
 * SIMPLE: Like checking if you have the right key
 */
bool sandbox_check_permission(sandbox_context_t* ctx, sandbox_permissions_t required_perm) {
    if (ctx == NULL || !ctx->is_sandboxed) {
        return true;  // Not sandboxed
    }
    
    return (ctx->permissions & required_perm) == required_perm;
}

/*
 * Check if path is absolute
 */
bool path_is_absolute(const char* path) {
    return (path != NULL && path[0] == '/');
}

/*
 * Get filename from path
 */
const char* path_get_filename(const char* path) {
    const char* filename = path;
    for (size_t i = 0; path[i] != '\0'; i++) {
        if (path[i] == '/') {
            filename = &path[i + 1];
        }
    }
    return filename;
}
