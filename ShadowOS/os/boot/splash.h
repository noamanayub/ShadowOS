/*
 * SHADOW OS BOOT SPLASH SCREEN
 * ============================
 * Loading animation like Linux/Windows boot
 */

#ifndef SPLASH_H
#define SPLASH_H

#include "../../kernel/types.h"

// Initialize splash screen
void splash_init(void);

// Show boot splash with logo
void splash_show(void);

// Update loading progress (0-100)
void splash_progress(int percent, const char* status);

// Hide splash and transition to desktop
void splash_hide(void);

// Draw spinning loader animation
void splash_animate(void);

#endif
