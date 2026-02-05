/*
 * SHADOW OS - INTEGRATION GUIDE
 * =============================
 * How to integrate security features into your kernel
 */

#ifndef INTEGRATION_GUIDE_H
#define INTEGRATION_GUIDE_H

/*
 * STEP-BY-STEP INTEGRATION
 * ========================
 * 
 * 1. UPDATE MAKEFILE
 * ------------------
 * Add security objects to build:
 * 
 * SECURITY_OBJS = build/security/sandbox.o \
 *                 build/security/ai_security.o \
 *                 build/security/syscall_security.o \
 *                 build/security/process_launcher.o
 * 
 * kernel.elf: $(KERNEL_OBJS) $(SECURITY_OBJS)
 * 
 * 
 * 2. INITIALIZE IN KERNEL MAIN
 * ---------------------------
 * In kernel.c, add:
 * 
 * #include "security/sandbox.h"
 * #include "security/ai_security.h"
 * #include "security/syscall_security.h"
 * #include "security/process_launcher.h"
 * 
 * void kernel_main(void) {
 *     // ... existing init ...
 *     
 *     sandbox_init();
 *     ai_security_init();
 *     syscall_security_init();
 *     process_launcher_init();
 *     
 *     // ... rest of kernel ...
 * }
 * 
 * 
 * 3. UPDATE SCHEDULER TO USE SANDBOX
 * ----------------------------------
 * In proc/scheduler.c, modify process_create():
 * 
 * process_t* process_create(const char* name, void (*entry_point)(void), 
 *                          uint32_t priority) {
 *     process_t* proc = kmalloc(sizeof(process_t));
 *     
 *     // ... existing initialization ...
 *     
 *     // NEW: Initialize security fields
 *     proc->sandbox = NULL;  // Will be set by launcher
 *     proc->ai_profile = NULL;
 *     proc->sandbox_root = NULL;
 *     proc->is_system_process = false;
 *     
 *     return proc;
 * }
 * 
 * 
 * 4. INTEGRATE WITH SYSCALL HANDLER
 * ---------------------------------
 * In arch/syscall.c, replace syscall handlers:
 * 
 * #include "../security/syscall_security.h"
 * 
 * // Get current process (from scheduler)
 * extern process_t* get_current_process(void);
 * 
 * int64_t syscall_dispatch(uint64_t syscall_num, uint64_t arg1, ...) {
 *     process_t* current = get_current_process();
 *     
 *     switch (syscall_num) {
 *         case SYS_OPEN:
 *             return sys_open_secure(current, (const char*)arg1, 
 *                                   (uint32_t)arg2);
 *         
 *         case SYS_READ:
 *             return sys_read_secure(current, (int)arg1, (void*)arg2, 
 *                                   (size_t)arg3);
 *         
 *         case SYS_WRITE:
 *             return sys_write_secure(current, (int)arg1, (const void*)arg2, 
 *                                    (size_t)arg3);
 *         
 *         case SYS_NETWORK:
 *             return sys_network_secure(current, (const char*)arg1, 
 *                                      (uint16_t)arg2);
 *         
 *         case SYS_CAMERA:
 *             return sys_camera_secure(current, (uint32_t)arg1);
 *         
 *         // ... other syscalls ...
 *     }
 * }
 * 
 * 
 * 5. INTEGRATE WITH GUI
 * ---------------------
 * In os/gui/icons.c, modify icon click handler:
 * 
 * #include "../../kernel/security/process_launcher.h"
 * 
 * void on_icon_click(icon_t* icon) {
 *     // Launch sandboxed process
 *     launch_result_t result = gui_spawn_process(icon->name, icon->app_path);
 *     
 *     if (result.success) {
 *         // Create window for the process
 *         window_t* win = window_create(result.pid, icon->name);
 *         window_show(win);
 *     } else {
 *         // Show error
 *         show_error_dialog(result.error_message);
 *     }
 * }
 * 
 * 
 * 6. USER PROMPT INTEGRATION
 * --------------------------
 * When AI returns DECISION_ASK_USER, show dialog:
 * 
 * bool syscall_prompt_user(process_t* proc, const char* message) {
 *     // Create GUI dialog
 *     dialog_t* dialog = dialog_create("Security Warning");
 *     dialog_add_text(dialog, message);
 *     dialog_add_button(dialog, "Allow", BUTTON_ALLOW);
 *     dialog_add_button(dialog, "Deny", BUTTON_DENY);
 *     
 *     // Block process until user responds
 *     process_block(proc);
 *     
 *     // Show dialog and wait
 *     int response = dialog_show_modal(dialog);
 *     
 *     // Resume process
 *     process_unblock(proc);
 *     
 *     // Learn from user feedback
 *     ai_security_user_feedback(proc->pid, SYSCALL_CAMERA, 
 *                              response == BUTTON_ALLOW);
 *     
 *     return (response == BUTTON_ALLOW);
 * }
 * 
 * 
 * 7. TESTING YOUR INTEGRATION
 * ---------------------------
 * 
 * Test 1: Path Traversal Protection
 * ----------------------------------
 * // Create test app
 * process_t* proc = process_create("TestApp", test_main, 10);
 * proc->sandbox = sandbox_create("/sandbox/test/", SANDBOX_PERM_READ);
 * 
 * // Try to escape
 * int fd = sys_open_secure(proc, "../../etc/passwd", O_RDONLY);
 * 
 * // Should return -1 (blocked)
 * assert(fd == -1);
 * assert(proc->sandbox->access_violations == 1);
 * 
 * 
 * Test 2: AI Security Agent
 * -------------------------
 * // Create calculator profile
 * app_profile_t* profile = ai_security_create_profile(1, "Calculator", 
 *                                                     APP_TYPE_CALCULATOR);
 * 
 * // Try to access camera
 * decision_t decision = ai_security_evaluate(1, SYSCALL_CAMERA, 
 *                                           RESOURCE_CAMERA);
 * 
 * // Should deny (calculator doesn't need camera)
 * assert(decision == DECISION_DENY || decision == DECISION_ASK_USER);
 * assert(profile->anomaly_score > 0.7);
 * 
 * 
 * Test 3: Sandboxed Process Launch
 * --------------------------------
 * launch_config_t config = {
 *     .app_name = "Calculator",
 *     .app_path = "/apps/calc",
 *     .sandbox_path = "/sandbox/apps/calculator/",
 *     .app_type = APP_TYPE_CALCULATOR,
 *     .perms = SANDBOX_PERM_READ | SANDBOX_PERM_WRITE,
 *     .priority = 10
 * };
 * 
 * launch_result_t result = launch_sandboxed_process(&config);
 * 
 * assert(result.success == true);
 * assert(result.pid > 0);
 * 
 * process_t* proc = process_get_by_pid(result.pid);
 * assert(proc->sandbox != NULL);
 * assert(proc->ai_profile != NULL);
 * assert(proc->is_system_process == false);
 * 
 * 
 * 8. PERFORMANCE OPTIMIZATION
 * ---------------------------
 * 
 * // Cache recent path validations
 * static struct {
 *     char path[MAX_PATH_LENGTH];
 *     bool valid;
 *     uint64_t timestamp;
 * } path_cache[256];
 * 
 * // Check cache before full validation
 * bool sandbox_validate_path_cached(sandbox_context_t* ctx, 
 *                                   const char* path, char* resolved) {
 *     uint64_t now = timer_get_ticks();
 *     
 *     for (int i = 0; i < 256; i++) {
 *         if (str_equal(path_cache[i].path, path) && 
 *             (now - path_cache[i].timestamp) < 1000) {
 *             // Cache hit!
 *             return path_cache[i].valid;
 *         }
 *     }
 *     
 *     // Cache miss - do full validation
 *     bool result = sandbox_validate_path(ctx, path, resolved);
 *     
 *     // Cache result
 *     // ... implementation ...
 *     
 *     return result;
 * }
 * 
 * 
 * 9. DEBUGGING TIPS
 * -----------------
 * 
 * // Enable debug logging
 * #define DEBUG_SECURITY 1
 * 
 * #if DEBUG_SECURITY
 * #define SEC_LOG(fmt, ...) serial_printf("[SECURITY] " fmt "\n", ##__VA_ARGS__)
 * #else
 * #define SEC_LOG(fmt, ...)
 * #endif
 * 
 * // In sandbox_validate_path():
 * SEC_LOG("Validating path: %s", requested_path);
 * SEC_LOG("Sandbox root: %s", ctx->sandbox_root);
 * SEC_LOG("Resolved: %s", resolved_path);
 * 
 * // In ai_security_evaluate():
 * SEC_LOG("App: %s, Syscall: %d, Anomaly: %.2f", 
 *         profile->app_name, syscall, anomaly);
 * 
 * 
 * 10. COMMON PITFALLS
 * -------------------
 * 
 * ❌ WRONG: Creating process without sandbox
 * process_t* proc = process_create("App", main, 10);
 * // proc->sandbox is NULL - INSECURE!
 * 
 * ✅ RIGHT: Always use process launcher
 * launch_result_t result = gui_spawn_process("App", "/apps/app");
 * // Sandbox is automatically created
 * 
 * 
 * ❌ WRONG: System processes in sandbox
 * process_t* kernel_proc = process_create("Kernel", kernel_main, 100);
 * kernel_proc->sandbox = sandbox_create("/", PERM_FULL);
 * // Kernel shouldn't be sandboxed!
 * 
 * ✅ RIGHT: Mark system processes
 * kernel_proc->is_system_process = true;
 * kernel_proc->sandbox = NULL;
 * 
 * 
 * ❌ WRONG: Bypassing security checks
 * int fd = vfs_open(path);  // Direct VFS call
 * // Bypasses sandbox and AI!
 * 
 * ✅ RIGHT: Always use secure syscalls
 * int fd = sys_open_secure(current_process, path, flags);
 * 
 */

#endif // INTEGRATION_GUIDE_H
