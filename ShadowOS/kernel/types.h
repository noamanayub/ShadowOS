#ifndef TYPES_H
#define TYPES_H

// Include stdint.h if compiling with a hosted compiler
#include <stdint.h>
#include <stddef.h>

// Define additional types not in stdint.h
#ifndef __UINTPTR_TYPE__
typedef uint64_t uintptr_t;
#endif

#ifndef __PTRDIFF_TYPE__
typedef int64_t ptrdiff_t;
#endif

// Boolean type
#ifndef __cplusplus
#ifndef bool
typedef uint8_t bool;
#define true 1
#define false 0
#endif
#endif

// NULL pointer
#ifndef NULL
#define NULL ((void*)0)
#endif

#endif
