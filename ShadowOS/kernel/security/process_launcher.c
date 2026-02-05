/*
 * SHADOW OS SECURE PROCESS LAUNCHER IMPLEMENTATION
 * ================================================
 * The "birthing room" for new sandboxed processes
 */

#include "process_launcher.h"
#include "../mem/memory.h"

// External functions from scheduler
extern process_t* process_create(const char* name, void (*entry_point)(void), uint32_t priority);

/*
 * Initialize process launcher
 */
void process_launcher_init(void) {
    // Initialize any global state
}

/*
 * Get default sandbox path based on app type
 * SIMPLE: Different types of apps get different "neighborhoods"
 */
const char* get_default_sandbox_path(app_type_t type) {
    switch (type) {
        case APP_TYPE_CALCULATOR:
            return "/sandbox/apps/calculator/";
        case APP_TYPE_TEXT_EDITOR:
            return "/sandbox/apps/editor/";
        case APP_TYPE_WEB_BROWSER:
            return "/sandbox/apps/browser/";
        case APP_TYPE_MEDIA_PLAYER:
            return "/sandbox/apps/media/";
        case APP_TYPE_GAME:
            return "/sandbox/apps/games/";
        case APP_TYPE_DEVELOPER:
            return "/sandbox/dev/";
        default:
            return "/sandbox/apps/unknown/";
    }
}

/*
 * Get default permissions based on app type
 * SIMPLE: Calculator gets minimal access, Browser gets more
 */
sandbox_permissions_t get_default_permissions(app_type_t type) {
    switch (type) {
        case APP_TYPE_CALCULATOR:
            // Calculator: Only read/write to its own files
            return SANDBOX_PERM_READ | SANDBOX_PERM_WRITE;
            
        case APP_TYPE_TEXT_EDITOR:
            // Text editor: Read/write files
            return SANDBOX_PERM_READ | SANDBOX_PERM_WRITE | SANDBOX_PERM_EXECUTE;
            
        case APP_TYPE_WEB_BROWSER:
            // Browser: Needs network, maybe camera
            return SANDBOX_PERM_READ | SANDBOX_PERM_WRITE | SANDBOX_PERM_NETWORK | SANDBOX_PERM_CAMERA;
            
        case APP_TYPE_MEDIA_PLAYER:
            // Media player: Read files, maybe network for streaming
            return SANDBOX_PERM_READ | SANDBOX_PERM_NETWORK;
            
        case APP_TYPE_GAME:
            // Games: Various permissions
            return SANDBOX_PERM_READ | SANDBOX_PERM_WRITE | SANDBOX_PERM_NETWORK;
            
        case APP_TYPE_DEVELOPER:
            // Dev tools: More permissions
            return SANDBOX_PERM_READ | SANDBOX_PERM_WRITE | SANDBOX_PERM_EXECUTE | SANDBOX_PERM_NETWORK;
            
        default:
            // Unknown: Minimal permissions
            return SANDBOX_PERM_READ;
    }
}

/*
 * Launch a sandboxed process
 * SIMPLE: The main function - creates a process in a jail
 */
launch_result_t launch_sandboxed_process(launch_config_t* config) {
    launch_result_t result;
    result.success = false;
    result.pid = 0;
    result.error_message[0] = '\0';
    
    if (config == NULL) {
        const char* err = "Config is NULL";
        for (int i = 0; err[i] && i < 127; i++) {
            result.error_message[i] = err[i];
        }
        result.error_message[127] = '\0';
        return result;
    }
    
    // Step 1: Create the process
    process_t* proc = process_create(config->app_name, NULL, config->priority);
    if (proc == NULL) {
        result.success = false;
        const char* err = "Failed to create process";
        for (int i = 0; err[i] && i < 127; i++) {
            result.error_message[i] = err[i];
        }
        return result;
    }
    
    // Step 2: Create sandbox context
    proc->sandbox = sandbox_create(config->sandbox_path, config->perms);
    if (proc->sandbox == NULL) {
        result.success = false;
        const char* err = "Failed to create sandbox";
        for (int i = 0; err[i] && i < 127; i++) {
            result.error_message[i] = err[i];
        }
        return result;
    }
    
    // Step 3: Set sandbox root (for namespace view)
    proc->sandbox_root = (char*)kmalloc(256);
    if (proc->sandbox_root != NULL) {
        int i = 0;
        while (config->sandbox_path[i] && i < 255) {
            proc->sandbox_root[i] = config->sandbox_path[i];
            i++;
        }
        proc->sandbox_root[i] = '\0';
    }
    
    // Step 4: Create AI security profile
    proc->ai_profile = (struct app_profile*)ai_security_create_profile(
        proc->pid, config->app_name, config->app_type);
    
    // Step 5: Mark as user process (not system)
    proc->is_system_process = false;
    
    // SUCCESS!
    result.success = true;
    result.pid = proc->pid;
    result.error_message[0] = '\0';
    
    return result;
}

/*
 * GUI -> Kernel Handshake Function
 * SIMPLE: Called when user clicks an icon on desktop
 * 
 * HANDSHAKE PROTOCOL:
 * 1. GUI detects icon click
 * 2. GUI calls this function with app name/path
 * 3. Kernel creates sandboxed process
 * 4. Kernel returns PID to GUI
 * 5. GUI creates window for the process
 * 6. Process starts executing
 */
launch_result_t gui_spawn_process(const char* app_name, const char* app_path) {
    // Create launch configuration
    launch_config_t config;
    
    // Initialize config to zero
    for (int i = 0; i < 64; i++) config.app_name[i] = 0;
    for (int i = 0; i < 256; i++) config.app_path[i] = 0;
    for (int i = 0; i < 256; i++) config.sandbox_path[i] = 0;
    
    // Copy app name
    int i = 0;
    while (app_name[i] && i < 63) {
        config.app_name[i] = app_name[i];
        i++;
    }
    config.app_name[i] = '\0';
    
    // Copy app path
    i = 0;
    while (app_path[i] && i < 255) {
        config.app_path[i] = app_path[i];
        i++;
    }
    config.app_path[i] = '\0';
    
    // Infer app type from name (simple heuristic)
    config.app_type = APP_TYPE_UNKNOWN;
    if (app_name[0] == 'C' || app_name[0] == 'c') {
        config.app_type = APP_TYPE_CALCULATOR;
    }
    // TODO: Better app type detection
    
    // Get default sandbox path and permissions
    const char* sandbox_path = get_default_sandbox_path(config.app_type);
    i = 0;
    while (sandbox_path[i] && i < 255) {
        config.sandbox_path[i] = sandbox_path[i];
        i++;
    }
    config.sandbox_path[i] = '\0';
    
    config.perms = get_default_permissions(config.app_type);
    config.priority = 10;  // Normal priority
    
    // Launch the sandboxed process
    return launch_sandboxed_process(&config);
}

/*
 * EXAMPLE USAGE FROM GUI:
 * 
 * When user clicks "Calculator" icon:
 * 
 * void on_icon_click(const char* app_name, const char* app_path) {
 *     launch_result_t result = gui_spawn_process(app_name, app_path);
 *     
 *     if (result.success) {
 *         // Success! Create GUI window for this PID
 *         create_window(result.pid, app_name);
 *     } else {
 *         // Error - show message
 *         show_error_dialog(result.error_message);
 *     }
 * }
 */
