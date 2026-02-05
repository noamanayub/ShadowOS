/*
 * SHADOW OS SECURE PROCESS LAUNCHER
 * =================================
 * Handles the "handshake" between GUI and Kernel
 * Spawns processes with sandbox jail already configured
 */

#ifndef PROCESS_LAUNCHER_H
#define PROCESS_LAUNCHER_H

#include "../types.h"
#include "../proc/scheduler.h"
#include "../security/sandbox.h"
#include "../security/ai_security.h"

// Launch configuration
typedef struct launch_config {
    char app_name[64];              // Name of application
    char app_path[256];             // Path to executable
    char sandbox_path[256];         // Sandbox root directory
    app_type_t app_type;            // Type of application
    sandbox_permissions_t perms;    // Initial permissions
    uint32_t priority;              // Process priority
} launch_config_t;

// Launch result
typedef struct launch_result {
    bool success;
    uint64_t pid;                   // Process ID if successful
    char error_message[128];        // Error if failed
} launch_result_t;

// Initialize process launcher
void process_launcher_init(void);

// Launch new sandboxed process
launch_result_t launch_sandboxed_process(launch_config_t* config);

// GUI -> Kernel handshake
launch_result_t gui_spawn_process(const char* app_name, const char* app_path);

// Default sandbox paths for different app types
const char* get_default_sandbox_path(app_type_t type);

// Default permissions for app types
sandbox_permissions_t get_default_permissions(app_type_t type);

#endif
