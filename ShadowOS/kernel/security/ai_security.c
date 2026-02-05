/*
 * SHADOW OS AI SECURITY AGENT IMPLEMENTATION
 * ==========================================
 * Reinforcement Learning-based Security Decision Engine
 */

#include "ai_security.h"
#include "../mem/memory.h"
#include "../int/timer.h"

// Global AI security agent
static ai_security_agent_t* global_agent = NULL;

// Anomaly thresholds
#define ANOMALY_THRESHOLD_LOW    0.3f
#define ANOMALY_THRESHOLD_HIGH   0.7f

// Reward/Penalty values
#define REWARD_USER_ALLOW      0.5f
#define REWARD_USER_DENY      -0.5f
#define REWARD_EXPECTED_BEHAVIOR  0.1f
#define PENALTY_ANOMALY       -0.3f

/*
 * Initialize AI Security Agent
 * SIMPLE: Boot up the AI security guard
 */
void ai_security_init(void) {
    global_agent = (ai_security_agent_t*)kmalloc(sizeof(ai_security_agent_t));
    
    if (global_agent != NULL) {
        global_agent->profiles = NULL;
        global_agent->learning_enabled = true;
        global_agent->learning_rate = 10;        // Alpha (scaled to 100)
        global_agent->discount_factor = 90;      // Gamma (scaled to 100)
        global_agent->exploration_rate = 20;     // Epsilon (scaled to 100)
        global_agent->total_decisions = 0;
        global_agent->user_interventions = 0;
    }
}

/*
 * Get global agent instance
 */
ai_security_agent_t* ai_security_get_agent(void) {
    return global_agent;
}

/*
 * Get application profile by ID
 */
app_profile_t* ai_security_get_profile(uint64_t app_id) {
    if (global_agent == NULL) return NULL;
    
    app_profile_t* current = global_agent->profiles;
    while (current != NULL) {
        if (current->app_id == app_id) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

/*
 * Create new application profile
 * SIMPLE: Create a "dossier" for a new app
 */
app_profile_t* ai_security_create_profile(uint64_t app_id, const char* app_name, app_type_t type) {
    if (global_agent == NULL) return NULL;
    
    app_profile_t* profile = (app_profile_t*)kmalloc(sizeof(app_profile_t));
    if (profile == NULL) return NULL;
    
    profile->app_id = app_id;
    profile->app_type = type;
    
    // Copy name
    int i = 0;
    while (app_name[i] && i < 63) {
        profile->app_name[i] = app_name[i];
        i++;
    }
    profile->app_name[i] = '\0';
    
    // Initialize statistics
    profile->file_accesses = 0;
    profile->network_requests = 0;
    profile->camera_requests = 0;
    profile->microphone_requests = 0;
    
    // Initialize RL parameters
    profile->anomaly_score = 0;
    profile->trust_level = 50;  // Start neutral (0-100 scale)
    profile->total_actions = 0;
    profile->blocked_actions = 0;
    
    // Initialize Q-values to 0
    for (int j = 0; j < 32; j++) {
        profile->q_values[j] = 0;
    }
    
    profile->behavior_history = NULL;
    
    // Add to agent's profile list
    profile->next = global_agent->profiles;
    global_agent->profiles = profile;
    
    return profile;
}

/*
 * Calculate anomaly score
 * SIMPLE: How "weird" is this request compared to normal behavior?
 * Returns: Fixed-point integer (0-100) representing anomaly percentage
 */
uint32_t ai_security_calculate_anomaly(app_profile_t* profile, syscall_type_t syscall, resource_type_t resource) {
    uint32_t score = 0;
    
    // Type-based anomaly detection
    switch (profile->app_type) {
        case APP_TYPE_CALCULATOR:
            // Calculator should NEVER need camera, network, etc.
            if (syscall == SYSCALL_CAMERA) score += 90;
            if (syscall == SYSCALL_NETWORK) score += 80;
            if (resource == RESOURCE_CAMERA) score += 90;
            if (resource == RESOURCE_NETWORK) score += 70;
            break;
            
        case APP_TYPE_TEXT_EDITOR:
            // Text editor might need files, but not camera
            if (syscall == SYSCALL_CAMERA) score += 90;
            if (syscall == SYSCALL_NETWORK) score += 40;
            if (resource == RESOURCE_CAMERA) score += 90;
            break;
            
        case APP_TYPE_WEB_BROWSER:
            // Browser needs network, might need camera (for video calls)
            if (syscall == SYSCALL_NETWORK) score += 0;  // Expected
            if (resource == RESOURCE_CAMERA) score += 20;  // Somewhat expected
            break;
            
        case APP_TYPE_MEDIA_PLAYER:
            // Media player needs file access, maybe network
            if (resource == RESOURCE_CAMERA) score += 80;
            break;
            
        default:
            score += 30;  // Unknown = moderate suspicion
            break;
    }
    
    // Frequency-based anomaly
    uint64_t recent_freq = ai_security_get_frequency(profile, syscall, 1000);  // Last 1000 ticks
    if (recent_freq > 100) {
        score += 30;  // Too many requests too quickly
    }
    
    // Trust level influence (higher trust = lower score)
    // score = score * (100 - trust_level) / 100
    score = (score * (100 - profile->trust_level)) / 100;
    
    // Clamp to [0, 100]
    if (score > 100) score = 100;
    
    return score;
}

/*
 * THE CORE AI DECISION ENGINE
 * SIMPLE: The AI bouncer - decides who gets in and who doesn't
 */
decision_t ai_security_evaluate(uint64_t app_id, syscall_type_t syscall, resource_type_t resource) {
    if (global_agent == NULL) return DECISION_ALLOW;
    
    app_profile_t* profile = ai_security_get_profile(app_id);
    if (profile == NULL) return DECISION_ASK_USER;  // Unknown app - ask user
    
    // Calculate anomaly score (0-100)
    uint32_t anomaly = ai_security_calculate_anomaly(profile, syscall, resource);
    profile->anomaly_score = anomaly;
    
    global_agent->total_decisions++;
    
    // Record this behavior
    ai_security_record_behavior(profile, syscall, resource);
    
    // Decision logic (thresholds: 30 and 70)
    if (anomaly < 30) {
        // Low anomaly - looks normal, allow it
        ai_security_reward(app_id, 10);  // +10
        return DECISION_ALLOW;
    } else if (anomaly > 70) {
        // High anomaly - very suspicious, block it
        ai_security_penalty(app_id, 30);  // -30
        profile->blocked_actions++;
        return DECISION_DENY;
    } else {
        // Medium anomaly - ask the user
        global_agent->user_interventions++;
        return DECISION_ASK_USER;
    }
}

/*
 * Update Q-values using RL algorithm
 * SIMPLE: The AI learns from experience
 */
void ai_security_update_q_values(app_profile_t* profile, syscall_type_t syscall, int32_t reward) {
    if (!global_agent->learning_enabled) return;
    
    // Simple Q-learning update: Q(s,a) = Q(s,a) + α * [r + γ * max(Q(s',a')) - Q(s,a)]
    int state_action = (int)syscall;  // Simplified state representation
    
    if (state_action >= 0 && state_action < 32) {
        int32_t old_q = profile->q_values[state_action];
        int32_t max_next_q = 0;
        
        // Find max Q-value for next state (simplified)
        for (int i = 0; i < 32; i++) {
            if (profile->q_values[i] > max_next_q) {
                max_next_q = profile->q_values[i];
            }
        }
        
        // Q-learning update (simplified integer math)
        // Q = Q + (reward + max_next_q - Q) / 10
        profile->q_values[state_action] = old_q + ((reward + max_next_q - old_q) / 10);
    }
}

/*
 * Apply positive reward
 * SIMPLE: Give the AI a treat for good behavior
 */
void ai_security_reward(uint64_t app_id, int32_t reward) {
    app_profile_t* profile = ai_security_get_profile(app_id);
    if (profile == NULL) return;
    
    // Increase trust level slightly
    profile->trust_level += reward / 10;
    if (profile->trust_level > 100) profile->trust_level = 100;
    
    // Update Q-values
    ai_security_update_q_values(profile, SYSCALL_OPEN, reward);
}

/*
 * Apply penalty
 * SIMPLE: Scold the AI for mistakes
 */
void ai_security_penalty(uint64_t app_id, int32_t penalty) {
    app_profile_t* profile = ai_security_get_profile(app_id);
    if (profile == NULL) return;
    
    // Decrease trust level
    profile->trust_level -= penalty / 10;
    if (profile->trust_level < 0) profile->trust_level = 0;
    
    // Update Q-values
    ai_security_update_q_values(profile, SYSCALL_OPEN, -penalty);
}

/*
 * Process user feedback
 * SIMPLE: Learn from the human expert
 */
void ai_security_user_feedback(uint64_t app_id, syscall_type_t syscall, bool user_allowed) {
    app_profile_t* profile = ai_security_get_profile(app_id);
    if (profile == NULL) return;
    
    if (user_allowed) {
        // User said "yes" - reward the model
        ai_security_reward(app_id, 50);  // +50
    } else {
        // User said "no" - penalize the model
        ai_security_penalty(app_id, 50);  // -50
    }
}

/*
 * Record behavior for pattern analysis
 */
void ai_security_record_behavior(app_profile_t* profile, syscall_type_t syscall, resource_type_t resource) {
    // Update statistics
    profile->total_actions++;
    
    switch (resource) {
        case RESOURCE_FILE:
            profile->file_accesses++;
            break;
        case RESOURCE_NETWORK:
            profile->network_requests++;
            break;
        case RESOURCE_CAMERA:
            profile->camera_requests++;
            break;
        case RESOURCE_MICROPHONE:
            profile->microphone_requests++;
            break;
        default:
            break;
    }
    
    // Add to behavior history
    behavior_record_t* record = (behavior_record_t*)kmalloc(sizeof(behavior_record_t));
    if (record != NULL) {
        record->syscall_type = syscall;
        record->resource = resource;
        record->timestamp = timer_get_ticks();
        record->frequency = 1;
        record->next = profile->behavior_history;
        profile->behavior_history = record;
    }
}

/*
 * Get frequency of syscall in time window
 */
uint64_t ai_security_get_frequency(app_profile_t* profile, syscall_type_t syscall, uint64_t time_window) {
    uint64_t count = 0;
    uint64_t current_time = timer_get_ticks();
    
    behavior_record_t* record = profile->behavior_history;
    while (record != NULL) {
        if (record->syscall_type == syscall && 
            (current_time - record->timestamp) <= time_window) {
            count++;
        }
        record = record->next;
    }
    
    return count;
}

/*
 * Infer application type from behavior patterns
 * SIMPLE: Guess what the app is by watching what it does
 */
app_type_t ai_security_infer_type(app_profile_t* profile) {
    // Simple heuristic-based inference
    if (profile->camera_requests == 0 && profile->network_requests == 0 &&
        profile->file_accesses < 10) {
        return APP_TYPE_CALCULATOR;
    }
    
    if (profile->network_requests > 100 && profile->camera_requests > 0) {
        return APP_TYPE_WEB_BROWSER;
    }
    
    if (profile->file_accesses > 50 && profile->network_requests < 5) {
        return APP_TYPE_TEXT_EDITOR;
    }
    
    return APP_TYPE_UNKNOWN;
}
