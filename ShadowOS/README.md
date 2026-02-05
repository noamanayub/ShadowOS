# 🖥️ SHADOW OS - Complete Operating System Development Guide

<div align="center">

![Shadow OS](https://img.shields.io/badge/Shadow%20OS-v1.0-00aaff?style=for-the-badge)
![Architecture](https://img.shields.io/badge/Architecture-x86__64-1c3846?style=for-the-badge)
![Language](https://img.shields.io/badge/Language-C%20%26%20Assembly-blue?style=for-the-badge)

**A Modern 64-bit Operating System Built From Scratch**

*Learn how to create your own operating system with a beautiful GUI*

</div>

---

## 📚 TABLE OF CONTENTS

1. [Introduction](#-introduction)
   - [What is an Operating System?](#what-is-an-operating-system)
   - [What is a Kernel?](#what-is-a-kernel)
   - [Why Build Your Own OS?](#why-build-your-own-os)
2. [Software Requirements](#-software-requirements)
   - [Windows Setup (WSL Method)](#windows-setup-wsl-method)
   - [Linux Setup](#linux-setup)
   - [Verification](#verification)
3. [Understanding the Concepts](#-understanding-the-concepts)
   - [Boot Process](#boot-process)
   - [Memory Management](#memory-management)
   - [Interrupts](#interrupts)
   - [Graphics Framebuffer](#graphics-framebuffer)
4. [Project Structure](#-project-structure)
5. [Step-by-Step Creation Guide](#-step-by-step-creation-guide)
6. [Building Shadow OS](#-building-shadow-os)
7. [Running Shadow OS](#-running-shadow-os)
8. [Features](#-features)
9. [Troubleshooting](#-troubleshooting)

---

## 🎯 INTRODUCTION

### What is an Operating System?

An **Operating System (OS)** is the most fundamental software that runs on a computer. It acts as an intermediary between the hardware and the user/applications.

```
┌─────────────────────────────────────┐
│         User Applications           │  ← Programs you use (Browser, Games, etc.)
├─────────────────────────────────────┤
│         Operating System            │  ← Shadow OS (what we're building!)
│  ┌──────────┐  ┌──────────────────┐ │
│  │   GUI    │  │    Terminal      │ │
│  │ Desktop  │  │     Shell        │ │
│  └──────────┘  └──────────────────┘ │
├─────────────────────────────────────┤
│             Kernel                  │  ← Core of the OS
│  • Memory Management                │
│  • Process Scheduling               │
│  • Hardware Drivers                 │
│  • Interrupt Handling               │
├─────────────────────────────────────┤
│           Hardware                  │  ← CPU, RAM, Disk, Screen, etc.
└─────────────────────────────────────┘
```

**What an OS does:**
- **Manages Hardware**: Controls CPU, memory, disk, display, keyboard, mouse
- **Runs Programs**: Loads and executes applications
- **Provides Interface**: GUI (graphical) or CLI (command line) for users
- **Manages Memory**: Allocates RAM to programs, prevents conflicts
- **Handles I/O**: Manages input (keyboard/mouse) and output (display)

### What is a Kernel?

The **Kernel** is the heart of an operating system. It's the first program that runs when you boot your computer (after the bootloader), and it stays in memory the entire time the computer is on.

**Kernel responsibilities:**
1. **Process Management**: Create, schedule, and terminate processes
2. **Memory Management**: Allocate/free RAM, handle virtual memory
3. **Device Drivers**: Communicate with hardware devices
4. **System Calls**: Provide API for programs to request OS services
5. **Interrupt Handling**: Respond to hardware events (keyboard press, timer tick)

```
┌────────────────────────────────────────┐
│              KERNEL                    │
│                                        │
│  ┌──────────┐  ┌──────────────────┐   │
│  │ Scheduler│  │ Memory Manager   │   │
│  │          │  │                  │   │
│  │ Process 1│  │ ┌──────────────┐ │   │
│  │ Process 2│  │ │  Heap        │ │   │
│  │ Process 3│  │ │  Allocation  │ │   │
│  └──────────┘  │ └──────────────┘ │   │
│                └──────────────────┘   │
│  ┌──────────┐  ┌──────────────────┐   │
│  │ Interrupt│  │    Drivers       │   │
│  │ Handler  │  │  • Keyboard      │   │
│  │ (IDT)    │  │  • Mouse         │   │
│  │          │  │  • Display       │   │
│  └──────────┘  └──────────────────┘   │
└────────────────────────────────────────┘
```

### Why Build Your Own OS?

- **Deep Learning**: Understand how computers really work at the lowest level
- **Full Control**: Every byte of code is yours
- **No Bloat**: Only features you need
- **Fun Challenge**: One of the most rewarding programming projects
- **Career Skills**: OS concepts apply to embedded systems, drivers, security

---

## 🔧 SOFTWARE REQUIREMENTS

### Windows Setup (WSL Method) - RECOMMENDED

Shadow OS is built using **WSL (Windows Subsystem for Linux)** which provides Linux tools on Windows.

#### Step 1: Install WSL

Open **PowerShell as Administrator** and run:

```powershell
wsl --install
```

Restart your computer when prompted. After restart, set up Ubuntu with a username/password.

#### Step 2: Install Build Tools in WSL

Open **Ubuntu (WSL)** terminal and run:

```bash
# Update package lists
sudo apt update

# Install all required tools
sudo apt install -y nasm clang lld make grub-pc-bin grub-common xorriso mtools
```

**What each tool does:**

| Tool | Purpose |
|------|---------|
| `nasm` | **Assembler** - Converts assembly code (.asm) to machine code. Used for boot.asm and interrupts.asm |
| `clang` | **C Compiler** - Converts C code (.c) to machine code. We use clang with x86_64-elf target for cross-compilation |
| `lld` / `ld` | **Linker** - Combines all compiled object files (.o) into one executable kernel.elf |
| `make` | **Build Automation** - Reads Makefile and runs all build commands automatically |
| `grub-pc-bin` | **Bootloader** - GRUB files needed to create bootable ISO. Loads our kernel when computer starts |
| `grub-common` | **GRUB Utilities** - Contains grub-mkrescue to create bootable ISO images |
| `xorriso` | **ISO Creator** - Creates ISO 9660 filesystem images (CD/DVD format) |
| `mtools` | **Disk Utilities** - Tools for working with FAT filesystems, needed by grub-mkrescue |

#### Step 3: Install QEMU (Emulator) on Windows

QEMU is a virtual machine that lets you test your OS without rebooting your computer.

**Option A: Download installer**
Download from: https://www.qemu.org/download/#windows

**Option B: Use winget**
```powershell
winget install qemu
```

Default installation path: `C:\Program Files\qemu\`

### Linux Setup

#### Ubuntu/Debian:
```bash
sudo apt update
sudo apt install -y nasm clang lld make grub-pc-bin grub-common xorriso mtools qemu-system-x86
```

#### Arch Linux:
```bash
sudo pacman -S nasm clang lld make grub xorriso mtools qemu-system-x86
```

#### Fedora:
```bash
sudo dnf install nasm clang lld make grub2-tools xorriso mtools qemu-system-x86
```

### Verification

Verify all tools are installed correctly:

```bash
# Check each tool
nasm --version          # Should show NASM version 2.14+
clang --version         # Should show Clang version 10.0+
ld --version            # Should show GNU ld
make --version          # Should show GNU Make
grub-mkrescue --version # Should show GRUB version
xorriso --version       # Should show xorriso version
```

**Expected Output:**
```
NASM version 2.15.05
clang version 14.0.0
GNU ld (GNU Binutils) 2.38
GNU Make 4.3
grub-mkrescue (GRUB) 2.06
xorriso 1.5.4
```

---

## 🧠 UNDERSTANDING THE CONCEPTS

### Boot Process

When you turn on a computer, this is what happens:

```
┌─────────────────────────────────────────────────────────────┐
│ STEP 1: BIOS/UEFI (Built into motherboard)                  │
│ • Computer powers on                                        │
│ • BIOS performs Power-On Self-Test (POST)                   │
│ • BIOS initializes hardware (RAM, display, keyboard)        │
│ • BIOS looks for bootable device (CD, USB, Hard Drive)      │
│ • BIOS loads first 512 bytes (boot sector) into memory      │
└─────────────────────────────────────────────────────────────┘
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ STEP 2: GRUB Bootloader (Loaded from our ISO)               │
│ • GRUB starts in 16-bit Real Mode                           │
│ • GRUB switches CPU to 32-bit Protected Mode                │
│ • GRUB reads our kernel.elf file from the ISO               │
│ • GRUB parses ELF header to find entry point                │
│ • GRUB sets up Multiboot2 information structure             │
│   (contains framebuffer address, memory map, etc.)          │
│ • GRUB jumps to our kernel entry point (_start in boot.asm) │
└─────────────────────────────────────────────────────────────┘
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ STEP 3: boot.asm (Our Assembly Code)                        │
│ • CPU is now in 32-bit Protected Mode (thanks to GRUB)      │
│ • Save Multiboot2 info pointer for later                    │
│ • Check if CPU supports 64-bit using CPUID instruction      │
│ • Set up 4-level paging tables (PML4→PDPT→PD→PT)            │
│ • Enable PAE (Physical Address Extension)                   │
│ • Set Long Mode Enable bit in EFER MSR                      │
│ • Enable paging                                             │
│ • Load 64-bit Global Descriptor Table (GDT)                 │
│ • Far jump to 64-bit code segment                           │
│ • CPU is now in 64-bit Long Mode!                           │
│ • Set up stack pointer                                      │
│ • Call kernel_main() in C                                   │
└─────────────────────────────────────────────────────────────┘
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ STEP 4: kernel_main() in C (kernel/kernel.c)                │
│ • Parse Multiboot2 info to get framebuffer address          │
│ • Initialize heap memory allocator (kmalloc/kfree)          │
│ • Set up Interrupt Descriptor Table (IDT) - 256 entries     │
│ • Initialize PIC (Programmable Interrupt Controller)        │
│ • Enable hardware interrupts                                │
│ • Initialize keyboard driver (IRQ1)                         │
│ • Initialize mouse driver (IRQ12)                           │
│ • Initialize framebuffer graphics                           │
│ • Show animated splash screen                               │
│ • Initialize GUI (desktop, taskbar, icons)                  │
│ • Enter main event loop forever                             │
└─────────────────────────────────────────────────────────────┘
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ STEP 5: Main Event Loop (Runs Forever)                      │
│ while (true) {                                              │
│     • Check for mouse movement/clicks                       │
│     • Check for keyboard input                              │
│     • Update GUI state                                      │
│     • Redraw screen (desktop, windows, cursor)              │
│     • Small delay to limit frame rate (~120 FPS)            │
│ }                                                           │
└─────────────────────────────────────────────────────────────┘
```

### Memory Management

An OS must manage RAM to prevent programs from overwriting each other.

**Shadow OS Memory Layout:**
```
Address              Content
───────────────────────────────────────────────────
0x00000000           Reserved (Real Mode IVT, BIOS Data)
    ↓
0x00100000 (1 MB)    ═══════════════════════════════
                     Kernel Code (.text section)
                     - boot.asm code
                     - kernel.c code
                     - All C functions
    ↓
0x????????           Kernel Data (.data section)
                     - Initialized global variables
    ↓
0x????????           Kernel BSS (.bss section)
                     - Uninitialized global variables
                     - Zeroed at startup
    ↓
0x00200000 (2 MB)    ═══════════════════════════════
                     HEAP START (16 MB total)
                     ├── Block 1: [header][data...]
                     ├── Block 2: [header][data...]
                     ├── Block 3: [header][data...]
                     └── ... kmalloc() allocates here
    ↓
0x01200000 (18 MB)   Heap End
    ↓
    ...              Free memory
    ↓
0xFD000000           ═══════════════════════════════
                     FRAMEBUFFER (Video Memory)
                     - 1024 × 768 × 4 = 3,145,728 bytes
                     - Writing here changes pixels!
    ↓
0xFFFFFFFF           End of 32-bit address space
```

**Heap Allocator Explained:**

```c
// Our heap uses a linked list of blocks
struct block_header {
    uint32_t size;        // Size of data area (not including header)
    uint32_t is_free;     // 1 = free, 0 = allocated
    struct block_header* next;  // Pointer to next block
};

// Memory layout:
// [header1][data1...][header2][data2...][header3][data3...]

// Allocate memory (like malloc in standard C)
void* ptr = kmalloc(1024);  // Get 1024 bytes
// kmalloc finds a free block >= 1024 bytes
// Splits the block if too large
// Marks block as used
// Returns pointer to data area (after header)

// Free memory when done
kfree(ptr);
// kfree finds the header before ptr
// Marks block as free
// (Future: could merge adjacent free blocks)
```

### Interrupts

**Interrupts** are signals that tell the CPU "stop what you're doing and handle this!"

**Why we need interrupts:**
- Without interrupts, the CPU would have to constantly check if a key was pressed
- With interrupts, the keyboard tells the CPU "hey, a key was pressed!"
- This is much more efficient

**Types of Interrupts in Shadow OS:**

| IRQ # | Vector # | Source | Description |
|-------|----------|--------|-------------|
| - | 0 | CPU | Division Error (divide by zero) |
| - | 6 | CPU | Invalid Opcode |
| - | 8 | CPU | Double Fault (error handling error) |
| - | 13 | CPU | General Protection Fault |
| - | 14 | CPU | Page Fault |
| 0 | 32 | PIT | Timer tick (~100 times/second) |
| 1 | 33 | Keyboard | Key pressed or released |
| 12 | 44 | Mouse | Mouse moved or button clicked |

**How Interrupts Work:**

```
1. Hardware event occurs (e.g., key pressed)
   
2. Device sends signal to PIC (Programmable Interrupt Controller)
   ┌──────────┐         ┌──────────┐
   │ Keyboard │ ──IRQ1──→│   PIC    │
   └──────────┘         └────┬─────┘
                             │
3. PIC sends interrupt to CPU│
                             ↓
4. CPU stops current execution
   ┌──────────────────────────────────────┐
   │ CPU was executing: gui_draw()        │
   │ → Stops mid-instruction              │
   │ → Saves current state (registers)    │
   │ → Looks up handler in IDT[33]        │
   └──────────────────────────────────────┘
   
5. CPU jumps to interrupt handler
   ┌──────────────────────────────────────┐
   │ keyboard_handler() {                 │
   │     char key = read_keyboard();      │
   │     handle_keypress(key);            │
   │     send_EOI_to_PIC();  // Done!     │
   │ }                                    │
   └──────────────────────────────────────┘
   
6. CPU restores state and continues
   ┌──────────────────────────────────────┐
   │ Returns to gui_draw()                │
   │ Continues exactly where it left off  │
   └──────────────────────────────────────┘
```

**IDT (Interrupt Descriptor Table):**
```c
// Array of 256 interrupt handlers
struct idt_entry {
    uint16_t offset_low;    // Handler address bits 0-15
    uint16_t selector;      // Code segment selector
    uint8_t  ist;           // Interrupt Stack Table
    uint8_t  type_attr;     // Type and attributes
    uint16_t offset_mid;    // Handler address bits 16-31
    uint32_t offset_high;   // Handler address bits 32-63
    uint32_t reserved;
} idt[256];

// Example: Register keyboard handler
idt[33].offset = (uint64_t)keyboard_handler;
idt[33].type_attr = 0x8E;  // Present, Ring 0, Interrupt Gate
```

### Graphics Framebuffer

Shadow OS uses a **linear framebuffer** for graphics - a region of memory where each pixel on screen is represented by bytes.

**How it works:**
```
Screen Resolution: 1024 × 768 pixels
Color Depth: 32 bits per pixel (BGRA format)

Framebuffer Memory (starting at 0xFD000000):
┌─────────────────────────────────────────────────┐
│ Pixel (0,0): [Blue][Green][Red][Alpha]  4 bytes │
│ Pixel (1,0): [Blue][Green][Red][Alpha]  4 bytes │
│ Pixel (2,0): [Blue][Green][Red][Alpha]  4 bytes │
│ ...                                             │
│ Pixel (1023,0): [B][G][R][A]           4 bytes │
│ ─────────── End of Row 0 ───────────────────── │
│ Pixel (0,1): [Blue][Green][Red][Alpha]  4 bytes │
│ Pixel (1,1): [Blue][Green][Red][Alpha]  4 bytes │
│ ...                                             │
└─────────────────────────────────────────────────┘

Total Size: 1024 × 768 × 4 = 3,145,728 bytes (3 MB)

Color Format (32-bit BGRA):
┌────────┬────────┬────────┬────────┐
│  Blue  │ Green  │  Red   │ Alpha  │
│ 8 bits │ 8 bits │ 8 bits │ 8 bits │
└────────┴────────┴────────┴────────┘
```

**Drawing Functions:**

```c
// Set a single pixel
void fb_set_pixel(uint32_t x, uint32_t y, uint32_t color) {
    if (x >= width || y >= height) return;  // Bounds check
    
    // Calculate offset: y * pixels_per_row + x
    uint32_t offset = y * (pitch / 4) + x;
    
    // Write color directly to video memory
    framebuffer[offset] = color;  // Instantly appears on screen!
}

// Fill a rectangle
void fb_fill_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t color) {
    for (uint32_t row = y; row < y + h; row++) {
        for (uint32_t col = x; col < x + w; col++) {
            fb_set_pixel(col, row, color);
        }
    }
}

// Draw a character (using 8x8 bitmap font)
void fb_draw_char(uint32_t x, uint32_t y, char c, uint32_t color) {
    uint8_t* bitmap = font_bitmap[(int)c];  // Get 8-byte bitmap
    
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (bitmap[row] & (0x80 >> col)) {  // Check bit
                fb_set_pixel(x + col, y + row, color);
            }
        }
    }
}
```

---

## 📁 PROJECT STRUCTURE

```
ShadowOS/
│
├── 📄 Makefile              # Build automation script
├── 📄 linker.ld             # Linker script (memory layout)
├── 📄 build_wsl.bat         # Windows batch file to build via WSL
├── 📄 create_iso.sh         # Script to create bootable ISO
├── 📄 README.md             # This file!
│
├── 📁 boot/                 # Bootloader code
│   ├── 📄 boot.asm          # Assembly: 32→64 bit transition
│   └── 📁 grub/
│       └── 📄 grub.cfg      # GRUB bootloader configuration
│
├── 📁 kernel/               # Kernel core
│   ├── 📄 kernel.c          # Main kernel entry point
│   ├── 📄 types.h           # Basic type definitions (uint32_t, etc.)
│   ├── 📄 multiboot2.h      # Multiboot2 standard header
│   │
│   ├── 📁 arch/             # Architecture-specific code
│   │   ├── 📄 syscall.c     # System call handling
│   │   └── 📄 syscall.h
│   │
│   ├── 📁 int/              # Interrupt handling
│   │   ├── 📄 idt.c         # Interrupt Descriptor Table setup
│   │   ├── 📄 idt.h
│   │   ├── 📄 pic.c         # Programmable Interrupt Controller
│   │   ├── 📄 pic.h
│   │   ├── 📄 timer.c       # System timer (PIT)
│   │   ├── 📄 timer.h
│   │   └── 📄 interrupts.asm # Low-level interrupt handlers
│   │
│   ├── 📁 mem/              # Memory management
│   │   ├── 📄 memory.c      # Heap allocator (kmalloc/kfree)
│   │   └── 📄 memory.h
│   │
│   └── 📁 proc/             # Process management
│       ├── 📄 scheduler.c   # Process scheduler
│       ├── 📄 scheduler.h
│       ├── 📄 elf64.c       # ELF executable loader
│       └── 📄 elf64.h
│
├── 📁 drivers/              # Hardware drivers
│   ├── 📁 keyboard/
│   │   ├── 📄 keyboard.c    # PS/2 keyboard driver
│   │   └── 📄 keyboard.h
│   │
│   ├── 📁 mouse/
│   │   ├── 📄 mouse.c       # PS/2 mouse driver
│   │   └── 📄 mouse.h
│   │
│   ├── 📁 serial/
│   │   ├── 📄 serial.c      # Serial port (for debugging)
│   │   └── 📄 serial.h
│   │
│   └── 📁 video/
│       ├── 📄 framebuffer.c # Framebuffer graphics driver
│       ├── 📄 framebuffer.h
│       ├── 📄 font.c        # 8x8 bitmap font rendering
│       └── 📄 font.h
│
├── 📁 os/                   # Operating system layer
│   ├── 📁 boot/
│   │   ├── 📄 splash.c      # Boot splash screen
│   │   └── 📄 splash.h
│   │
│   ├── 📁 gui/
│   │   ├── 📄 gui.c         # Desktop, taskbar, start menu
│   │   ├── 📄 gui.h
│   │   ├── 📄 window.c      # Window manager
│   │   ├── 📄 window.h
│   │   ├── 📄 icons.c       # Desktop icons
│   │   └── 📄 icons.h
│   │
│   ├── 📁 terminal/
│   │   ├── 📄 terminal.c    # Command-line terminal
│   │   └── 📄 terminal.h
│   │
│   └── 📁 fs/               # File system (future)
│
├── 📁 build/                # Compiled object files (auto-generated)
│   ├── 📁 boot/
│   ├── 📁 kernel/
│   ├── 📁 drivers/
│   └── 📁 os/
│
├── 📁 iso/                  # ISO image structure
│   └── 📁 boot/
│       ├── 📄 kernel.elf    # Compiled kernel (copied here)
│       └── 📁 grub/
│           └── 📄 grub.cfg  # GRUB config (copied here)
│
└── 📄 Shadow.iso            # Final bootable ISO (generated)
```

### File Descriptions

#### Core Build Files

| File | Description |
|------|-------------|
| `Makefile` | Automates the entire build process. Run `make` to compile everything |
| `linker.ld` | Tells the linker where to place code sections in memory |
| `build_wsl.bat` | Windows batch script that runs `make` through WSL |
| `create_iso.sh` | Bash script to create bootable ISO with GRUB |

#### Boot Files

| File | Description |
|------|-------------|
| `boot/boot.asm` | **Most critical file!** Assembly code that transitions CPU from 32-bit Protected Mode to 64-bit Long Mode. Sets up paging, GDT, and calls `kernel_main()` |
| `boot/grub/grub.cfg` | GRUB configuration - sets timeout, menu entry, kernel path |

#### Kernel Core

| File | Description |
|------|-------------|
| `kernel/kernel.c` | Main entry point. Initializes all subsystems and runs main loop |
| `kernel/types.h` | Type definitions: `uint8_t`, `uint16_t`, `uint32_t`, `uint64_t`, `bool` |
| `kernel/multiboot2.h` | Structures for parsing Multiboot2 information from GRUB |

#### Interrupt Handling

| File | Description |
|------|-------------|
| `kernel/int/idt.c` | Sets up 256-entry Interrupt Descriptor Table |
| `kernel/int/pic.c` | Initializes 8259 PIC, remaps IRQs to vectors 32-47 |
| `kernel/int/timer.c` | Configures PIT for ~100 Hz system tick |
| `kernel/int/interrupts.asm` | Assembly interrupt stubs that save/restore registers |

#### Memory Management

| File | Description |
|------|-------------|
| `kernel/mem/memory.c` | Heap allocator with `kmalloc()`, `kfree()`, `krealloc()` |

#### Drivers

| File | Description |
|------|-------------|
| `drivers/keyboard/keyboard.c` | PS/2 keyboard - scan code to ASCII conversion |
| `drivers/mouse/mouse.c` | PS/2 mouse - handles packets, tracks position |
| `drivers/video/framebuffer.c` | Graphics primitives: pixel, line, rect, circle, gradient |
| `drivers/video/font.c` | 8x8 bitmap font for all printable ASCII characters |

#### GUI System

| File | Description |
|------|-------------|
| `os/gui/gui.c` | Desktop background, taskbar with S logo, animated start menu |
| `os/gui/window.c` | Window creation, title bar, close button, z-ordering |
| `os/gui/icons.c` | Desktop icons with 3D effects, double-click handling |
| `os/terminal/terminal.c` | Terminal emulator with command parsing |
| `os/boot/splash.c` | Animated boot splash with Shadow OS logo |

---

## 🛠️ STEP-BY-STEP CREATION GUIDE

This section explains how Shadow OS was created from scratch.

### Step 1: Create Project Structure

```bash
# Create all directories
mkdir -p ShadowOS/{boot/grub,kernel/{arch,int,mem,proc},drivers/{keyboard,mouse,serial,video},os/{boot,gui,terminal,fs},build/{boot,kernel/{arch,int,mem,proc},drivers/{keyboard,mouse,serial,video},os/{boot,gui,terminal}},iso/boot/grub}

cd ShadowOS
```

### Step 2: Create Type Definitions (kernel/types.h)

Every OS needs basic type definitions:

```c
// kernel/types.h
#ifndef TYPES_H
#define TYPES_H

// Exact-width integer types
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;

typedef signed char        int8_t;
typedef signed short       int16_t;
typedef signed int         int32_t;
typedef signed long long   int64_t;

// Size type
typedef uint64_t size_t;

// Boolean
typedef enum { false = 0, true = 1 } bool;

// NULL pointer
#define NULL ((void*)0)

#endif
```

### Step 3: Create Multiboot2 Header (boot/boot.asm)

GRUB needs a special header to recognize our kernel:

```nasm
; boot/boot.asm

; Multiboot2 constants
MULTIBOOT2_MAGIC    equ 0xE85250D6
MULTIBOOT2_ARCH     equ 0              ; i386/x86
MULTIBOOT2_LENGTH   equ multiboot2_header_end - multiboot2_header
MULTIBOOT2_CHECKSUM equ -(MULTIBOOT2_MAGIC + MULTIBOOT2_ARCH + MULTIBOOT2_LENGTH)

section .multiboot2
align 8
multiboot2_header:
    dd MULTIBOOT2_MAGIC
    dd MULTIBOOT2_ARCH
    dd MULTIBOOT2_LENGTH
    dd MULTIBOOT2_CHECKSUM
    
    ; Framebuffer tag - request 1024x768x32
    align 8
    dw 5                    ; Type: framebuffer
    dw 0                    ; Flags
    dd 20                   ; Size of tag
    dd 1024                 ; Width
    dd 768                  ; Height
    dd 32                   ; Bits per pixel
    
    ; End tag
    align 8
    dw 0                    ; Type: end
    dw 0                    ; Flags
    dd 8                    ; Size
multiboot2_header_end:
```

### Step 4: Setup 64-bit Long Mode (boot/boot.asm continued)

```nasm
section .text
bits 32

global _start
extern kernel_main

_start:
    ; Save multiboot info pointer
    mov edi, ebx            ; Multiboot info pointer
    mov esi, eax            ; Multiboot magic
    
    ; Disable interrupts
    cli
    
    ; Check for CPUID
    call check_cpuid
    
    ; Check for Long Mode
    call check_long_mode
    
    ; Setup paging
    call setup_paging
    
    ; Enable PAE
    mov eax, cr4
    or eax, 1 << 5          ; Set PAE bit
    mov cr4, eax
    
    ; Enable Long Mode
    mov ecx, 0xC0000080     ; EFER MSR
    rdmsr
    or eax, 1 << 8          ; Set LM bit
    wrmsr
    
    ; Enable paging
    mov eax, cr0
    or eax, 1 << 31         ; Set PG bit
    mov cr0, eax
    
    ; Load 64-bit GDT
    lgdt [gdt64.pointer]
    
    ; Far jump to 64-bit code
    jmp gdt64.code:long_mode_start

; ... (paging setup, GDT, etc.)

bits 64
long_mode_start:
    ; Setup segment registers
    mov ax, gdt64.data
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    
    ; Setup stack
    mov rsp, stack_top
    
    ; Call C kernel
    call kernel_main
    
    ; Halt if kernel returns
    cli
.hang:
    hlt
    jmp .hang
```

### Step 5: Create the Kernel Main (kernel/kernel.c)

```c
// kernel/kernel.c

#include "types.h"
#include "multiboot2.h"
#include "mem/memory.h"
#include "int/idt.h"
#include "int/pic.h"
#include "../drivers/keyboard/keyboard.h"
#include "../drivers/mouse/mouse.h"
#include "../drivers/video/framebuffer.h"
#include "../os/boot/splash.h"
#include "../os/gui/gui.h"

void kernel_main(uint32_t magic, struct multiboot_info* mb_info) {
    // Step 1: Verify Multiboot2
    if (magic != MULTIBOOT2_MAGIC) {
        while(1) __asm__ volatile("hlt");
    }
    
    // Step 2: Parse Multiboot2 info for framebuffer
    parse_multiboot(mb_info);
    
    // Step 3: Initialize memory allocator
    memory_init();
    
    // Step 4: Initialize interrupts
    idt_init();
    pic_init();
    pic_unmask_irq(0);   // Timer
    pic_unmask_irq(1);   // Keyboard
    pic_unmask_irq(12);  // Mouse
    
    // Step 5: Enable interrupts
    __asm__ volatile("sti");
    
    // Step 6: Initialize drivers
    keyboard_init();
    mouse_init();
    framebuffer_init();
    
    // Step 7: Show splash screen
    splash_show();
    
    // Step 8: Initialize GUI
    gui_init();
    
    // Step 9: Main event loop
    while (1) {
        // Handle input
        gui_update();
        
        // Redraw screen
        gui_draw();
        
        // Small delay for frame limiting
        for (volatile int i = 0; i < 10000; i++);
    }
}
```

### Step 6: Create Memory Allocator (kernel/mem/memory.c)

```c
// kernel/mem/memory.c

#include "memory.h"

#define HEAP_START 0x200000    // 2 MB
#define HEAP_SIZE  0x1000000   // 16 MB

typedef struct block_header {
    size_t size;
    bool is_free;
    struct block_header* next;
} block_header_t;

static block_header_t* heap_head = NULL;

void memory_init(void) {
    heap_head = (block_header_t*)HEAP_START;
    heap_head->size = HEAP_SIZE - sizeof(block_header_t);
    heap_head->is_free = true;
    heap_head->next = NULL;
}

void* kmalloc(size_t size) {
    // Align to 8 bytes
    size = (size + 7) & ~7;
    
    block_header_t* current = heap_head;
    
    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            // Split block if much larger
            if (current->size > size + sizeof(block_header_t) + 16) {
                block_header_t* new_block = (block_header_t*)
                    ((uint8_t*)current + sizeof(block_header_t) + size);
                new_block->size = current->size - size - sizeof(block_header_t);
                new_block->is_free = true;
                new_block->next = current->next;
                
                current->size = size;
                current->next = new_block;
            }
            
            current->is_free = false;
            return (void*)((uint8_t*)current + sizeof(block_header_t));
        }
        current = current->next;
    }
    
    return NULL; // Out of memory
}

void kfree(void* ptr) {
    if (ptr == NULL) return;
    
    block_header_t* header = (block_header_t*)
        ((uint8_t*)ptr - sizeof(block_header_t));
    header->is_free = true;
    
    // TODO: Merge adjacent free blocks
}
```

### Step 7: Create Linker Script (linker.ld)

```ld
/* linker.ld */

ENTRY(_start)

SECTIONS
{
    . = 1M;  /* Start at 1 MB */
    
    .text BLOCK(4K) : ALIGN(4K)
    {
        *(.multiboot2)  /* Multiboot header first! */
        *(.text)
    }
    
    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata)
    }
    
    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data)
    }
    
    .bss BLOCK(4K) : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }
}
```

### Step 8: Create Makefile

```makefile
# Makefile

# Compiler settings
ASM = nasm
CC = clang
LD = ld

ASMFLAGS = -f elf64
CFLAGS = --target=x86_64-elf -ffreestanding -fno-stack-protector \
         -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -O2
LDFLAGS = -T linker.ld -nostdlib -m elf_x86_64

# Find all source files
ASM_SRCS = boot/boot.asm kernel/int/interrupts.asm
C_SRCS = $(shell find kernel drivers os -name '*.c')

# Object files
ASM_OBJS = $(patsubst %.asm,build/%.o,$(ASM_SRCS))
C_OBJS = $(patsubst %.c,build/%.o,$(C_SRCS))
ALL_OBJS = $(ASM_OBJS) $(C_OBJS)

# Default target
all: Shadow.iso

# Compile assembly
build/%.o: %.asm
	@mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS) $< -o $@

# Compile C
build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Link kernel
build/kernel.elf: $(ALL_OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

# Create ISO
Shadow.iso: build/kernel.elf
	@mkdir -p iso/boot/grub
	cp build/kernel.elf iso/boot/
	cp boot/grub/grub.cfg iso/boot/grub/
	grub-mkrescue -o Shadow.iso iso/

# Clean
clean:
	rm -rf build Shadow.iso

.PHONY: all clean
```

### Step 9: Create GRUB Configuration (boot/grub/grub.cfg)

```
# boot/grub/grub.cfg

set timeout=3
set default=0

menuentry "Shadow OS" {
    multiboot2 /boot/kernel.elf
    boot
}
```

---

## 🔨 BUILDING SHADOW OS

### Quick Build (Recommended)

**On Windows with WSL:**

```powershell
# Navigate to project directory
cd "C:\Users\YourName\Desktop\Shadow OS\ShadowOS"

# Build using WSL
wsl bash -c "make clean && make"
```

**On Linux:**

```bash
cd ~/ShadowOS
make clean && make
```

### What Happens During Build

```
1. NASM assembles boot.asm and interrupts.asm
   boot/boot.asm → build/boot/boot.o
   kernel/int/interrupts.asm → build/kernel/int/interrupts.o

2. Clang compiles all C files
   kernel/kernel.c → build/kernel/kernel.o
   kernel/mem/memory.c → build/kernel/mem/memory.o
   ... (all .c files)

3. LD links everything into kernel.elf
   All .o files → build/kernel.elf
   Uses linker.ld for memory layout

4. grub-mkrescue creates bootable ISO
   build/kernel.elf + grub.cfg → Shadow.iso
```

### Expected Output

```
Assembling boot/boot.asm...
Assembling kernel/int/interrupts.asm...
Compiling kernel/kernel.c...
Compiling kernel/mem/memory.c...
... (more files)
Linking kernel...
✓ Kernel linked: build/kernel.elf
Creating ISO image...
✓ ISO created: Shadow.iso (≈2.5 MB)
```

---

## 🚀 RUNNING SHADOW OS

### Method 1: QEMU (Fastest for Testing)

**Windows:**
```powershell
& "C:\Program Files\qemu\qemu-system-x86_64.exe" -cdrom Shadow.iso -m 512M -boot d
```

**Linux:**
```bash
qemu-system-x86_64 -cdrom Shadow.iso -m 512M -boot d
```

**Useful QEMU Options:**

| Option | Description |
|--------|-------------|
| `-cdrom Shadow.iso` | Boot from our ISO file |
| `-m 512M` | Allocate 512 MB RAM to VM |
| `-boot d` | Boot from CD-ROM (d = first CD drive) |
| `-serial stdio` | Send serial output to terminal (debugging) |
| `-enable-kvm` | Hardware acceleration (Linux only) |
| `-full-screen` | Start in full screen mode |

### Method 2: VirtualBox

1. **Create New Virtual Machine:**
   - Click "New"
   - Name: `Shadow OS`
   - Type: `Other`
   - Version: `Other/Unknown (64-bit)` ⚠️ **MUST be 64-bit!**
   - Memory: `512 MB` or more
   - Hard disk: `Do not add a virtual hard disk`

2. **Configure Settings:**
   - Go to Settings → Storage
   - Click empty CD icon under "Controller: IDE"
   - Click CD icon on right → "Choose a disk file"
   - Select `Shadow.iso`

3. **Start the VM:**
   - Click "Start"
   - Shadow OS should boot!

### Method 3: VMware

1. **Create New VM:**
   - File → New Virtual Machine
   - Custom → Next
   - Guest OS: `Other` → `Other 64-bit`

2. **Add ISO:**
   - Edit VM Settings
   - CD/DVD → Use ISO image file
   - Browse to `Shadow.iso`

3. **Power On**

### Method 4: Real Hardware (Advanced)

**⚠️ Warning:** This will overwrite the USB drive!

**Linux:**
```bash
# Find your USB drive (usually /dev/sdb or /dev/sdc)
lsblk

# Write ISO to USB (replace sdX with your drive!)
sudo dd if=Shadow.iso of=/dev/sdX bs=4M status=progress sync
```

**Windows:**
Use [Rufus](https://rufus.ie/) to write ISO to USB drive.

**Boot from USB:**
1. Insert USB drive
2. Restart computer
3. Enter BIOS (usually F2, F12, Del, or Esc during boot)
4. Change boot order to USB first
5. Save and restart

---

## ✨ FEATURES

### Current Features (v1.0)

| Category | Feature | Description |
|----------|---------|-------------|
| **Kernel** | 64-bit Long Mode | Full x86_64 support with 4-level paging |
| **Kernel** | Memory Allocator | Heap with `kmalloc()`, `kfree()`, `krealloc()` |
| **Kernel** | Interrupts | IDT with 256 entries, PIC, timer, keyboard, mouse |
| **Kernel** | Process Scheduler | Round-robin scheduling (basic) |
| **Drivers** | PS/2 Keyboard | Full keyboard support with scan code translation |
| **Drivers** | PS/2 Mouse | Mouse movement and button clicks |
| **Drivers** | Framebuffer | 1024×768×32bpp graphics |
| **Drivers** | Bitmap Font | 8×8 font for all printable ASCII |
| **GUI** | Desktop | Gradient background with wallpaper |
| **GUI** | Taskbar | Glass-effect bar with S logo button |
| **GUI** | Start Menu | Animated slide-up menu |
| **GUI** | Desktop Icons | Files, Settings, Trash, About, Terminal |
| **GUI** | Windows | Draggable windows with title bar |
| **GUI** | Mouse Cursor | Custom cursor that follows mouse |
| **Boot** | Splash Screen | Animated Shadow OS logo |
| **Boot** | GRUB | Clean boot menu with 3-second timeout |

### Visual Preview

```
┌─────────────────────────────────────────────────────────────┐
│  Shadow OS v1.0                                             │
│                                                             │
│     ┌────────┐  ┌────────┐  ┌────────┐  ┌────────┐         │
│     │   📁   │  │   ⚙️   │  │   🗑️   │  │   ℹ️   │         │
│     │ Files  │  │Settings│  │ Trash  │  │ About  │         │
│     └────────┘  └────────┘  └────────┘  └────────┘         │
│                                                             │
│     ┌────────┐                                              │
│     │  >_    │              ┌────────────────────┐          │
│     │Terminal│              │ Terminal      [X]  │          │
│     └────────┘              ├────────────────────┤          │
│                             │ shadow@os:~$ _     │          │
│                             │                    │          │
│           ↖ (mouse cursor)  │                    │          │
│                             └────────────────────┘          │
│                                                             │
├─────────────────────────────────────────────────────────────┤
│ (S)│                                    │🔊 📶 🔋│ 12:30 PM │
└─────────────────────────────────────────────────────────────┘
```

---

## 🔧 TROUBLESHOOTING

### Build Errors

#### "nasm: command not found"
```bash
# Install NASM
sudo apt install nasm
```

#### "clang: command not found"
```bash
# Install Clang
sudo apt install clang
```

#### "grub-mkrescue: command not found"
```bash
# Install GRUB tools
sudo apt install grub-pc-bin grub-common
```

#### "xorriso: command not found"
```bash
sudo apt install xorriso
```

### Runtime Errors

#### Black screen after boot
- **Cause:** Framebuffer not initialized
- **Fix:** Check Multiboot2 framebuffer tag is correct

#### Triple fault / Reboot loop
- **Cause:** CPU exception not handled
- **Fix:** Verify IDT is set up correctly, check paging tables

#### Mouse not moving
- **Cause:** Mouse IRQ not enabled
- **Fix:** Enable IRQ12 in PIC: `pic_unmask_irq(12)`

#### Keyboard not working
- **Cause:** Keyboard IRQ not enabled
- **Fix:** Enable IRQ1 in PIC: `pic_unmask_irq(1)`

### Debug Tips

1. **Use Serial Output:**
   ```c
   // Add to kernel
   void serial_write(const char* str) {
       while (*str) {
           outb(0x3F8, *str++);
       }
   }
   
   // Use it
   serial_write("Debug: reached here!\n");
   ```
   
   Run QEMU with: `qemu-system-x86_64 -cdrom Shadow.iso -serial stdio`

2. **Use QEMU Monitor:**
   - Press `Ctrl+Alt+2` to switch to monitor
   - Type `info registers` to see CPU state
   - Type `x/10x 0x100000` to examine memory
   - Press `Ctrl+Alt+1` to switch back

---

## 📖 LEARNING RESOURCES

### Recommended Books

1. **"Operating Systems: Three Easy Pieces"** (FREE online)
   - https://pages.cs.wisc.edu/~remzi/OSTEP/
   - Best introduction to OS concepts

2. **"Modern Operating Systems"** by Andrew Tanenbaum
   - Comprehensive OS textbook

3. **"Operating System Concepts"** by Silberschatz
   - Classic "dinosaur book"

### Online Resources

- **OSDev Wiki**: https://wiki.osdev.org/
  - Essential resource for OS development
  - Has tutorials for everything

- **Intel Manuals**: https://www.intel.com/sdm
  - Official x86-64 documentation
  - Volume 3: System Programming Guide

- **Multiboot2 Spec**: https://www.gnu.org/software/grub/manual/multiboot2/

### Video Tutorials

- Search "OS Development from Scratch" on YouTube
- "Write Your Own Operating System" series
- "Nanobyte OS" tutorial series

---

## 🤝 CONTRIBUTING

Want to improve Shadow OS? Here are some ideas:

- [ ] Add FAT32 file system support
- [ ] Implement more terminal commands
- [ ] Add network driver (RTL8139 or E1000)
- [ ] Improve window manager (resize, minimize)
- [ ] Add sound support (PC Speaker or AC97)
- [ ] Create more desktop themes

---

## 📝 LICENSE

Shadow OS is an educational project. Feel free to learn from, modify, and share the code!

---

<div align="center">

### 🌟 Built from Scratch 🌟

*"The journey of a thousand miles begins with a single `mov`"*

**Shadow OS v1.0**

</div>
