/*
 * SHADOW OS REINFORCEMENT LEARNING SECURITY AGENT
 * ==============================================
 * AI-Powered Anomaly Detection and Decision Engine
 * Uses Reinforcement Learning to learn application behavior patterns
 */

#ifndef AI_SECURITY_H
#define AI_SECURITY_H

#include "../types.h"
#include "sandbox.h"

// Resource types that can be accessed
typedef enum {
    RESOURCE_FILE,
    RESOURCE_NETWORK,
    RESOURCE_CAMERA,
    RESOURCE_MICROPHONE,
    RESOURCE_USB,
    RESOURCE_BLUETOOTH,
    RESOURCE_GPS
} resource_type_t;

// Application categories (learned or manually set)
typedef enum {
    APP_TYPE_UNKNOWN,
    APP_TYPE_CALCULATOR,
    APP_TYPE_TEXT_EDITOR,
    APP_TYPE_WEB_BROWSER,
    APP_TYPE_MEDIA_PLAYER,
    APP_TYPE_GAME,
    APP_TYPE_SYSTEM,
    APP_TYPE_DEVELOPER
} app_type_t;

// System call types for monitoring
typedef enum {
    SYSCALL_OPEN,
    SYSCALL_READ,
    SYSCALL_WRITE,
    SYSCALL_NETWORK,
    SYSCALL_CAMERA,
    SYSCALL_EXEC
} syscall_type_t;

// Decision outcomes
typedef enum {
    DECISION_ALLOW,
    DECISION_DENY,
    DECISION_ASK_USER
} decision_t;

// Behavior record for a single system call
typedef struct behavior_record {
    syscall_type_t syscall_type;
    resource_type_t resource;
    uint64_t timestamp;
    uint64_t frequency;              // How many times in last window
    struct behavior_record* next;
} behavior_record_t;

// Application profile (learned behavior)
typedef struct app_profile {
    uint64_t app_id;                // Process/App identifier
    char app_name[64];
    app_type_t app_type;
    
    // Behavior statistics
    uint64_t file_accesses;
    uint64_t network_requests;
    uint64_t camera_requests;
    uint64_t microphone_requests;
    
    // RL Model parameters
    uint32_t anomaly_score;         // Current anomaly score (0-100)
    uint32_t trust_level;           // Trust level (0-100)
    
    // Reinforcement learning state
    int32_t q_values[32];           // Q-values for different action-state pairs
    uint64_t total_actions;
    uint64_t blocked_actions;
    
    behavior_record_t* behavior_history;
    struct app_profile* next;
} app_profile_t;

// AI Security Agent context
typedef struct ai_security_agent {
    app_profile_t* profiles;        // Linked list of app profiles
    bool learning_enabled;          // Is RL learning active?
    uint32_t learning_rate;         // RL learning rate (scaled 0-100)
    uint32_t discount_factor;       // RL discount factor (scaled 0-100)
    uint32_t exploration_rate;      // Epsilon for epsilon-greedy (scaled 0-100)
    uint64_t total_decisions;
    uint64_t user_interventions;
} ai_security_agent_t;

// Initialize AI Security subsystem
void ai_security_init(void);
ai_security_agent_t* ai_security_get_agent(void);

// Profile management
app_profile_t* ai_security_get_profile(uint64_t app_id);
app_profile_t* ai_security_create_profile(uint64_t app_id, const char* app_name, app_type_t type);

// Decision engine - THE CORE AI FUNCTION
decision_t ai_security_evaluate(uint64_t app_id, syscall_type_t syscall, resource_type_t resource);

// Calculate anomaly score based on app behavior
uint32_t ai_security_calculate_anomaly(app_profile_t* profile, syscall_type_t syscall, resource_type_t resource);

// Reinforcement learning functions
void ai_security_reward(uint64_t app_id, int32_t reward);
void ai_security_penalty(uint64_t app_id, int32_t penalty);
void ai_security_user_feedback(uint64_t app_id, syscall_type_t syscall, bool user_allowed);

// Update Q-values using RL algorithm
void ai_security_update_q_values(app_profile_t* profile, syscall_type_t syscall, int32_t reward);

// Behavior tracking
void ai_security_record_behavior(app_profile_t* profile, syscall_type_t syscall, resource_type_t resource);
uint64_t ai_security_get_frequency(app_profile_t* profile, syscall_type_t syscall, uint64_t time_window);

// Type inference - guess app type from behavior
app_type_t ai_security_infer_type(app_profile_t* profile);

#endif
