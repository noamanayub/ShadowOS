# ============================================================================
# SHADOW OS MAKEFILE
# ============================================================================
# SIMPLE EXPLANATION: This automates building Shadow OS from source code
# to bootable ISO. Just type "make" to build everything!
# ============================================================================

# Toolchain
AS = nasm
CC = clang
LD = ld
GRUB_MKRESCUE = grub-mkrescue

# Flags
ASFLAGS = -f elf64
CFLAGS = --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone \
         -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2
LDFLAGS = -T linker.ld -nostdlib -m elf_x86_64

# Directories
BUILD_DIR = build
ISO_DIR = iso
BOOT_DIR = boot
KERNEL_DIR = kernel
DRIVERS_DIR = drivers
OS_DIR = os

# Source files
ASM_SOURCES = $(BOOT_DIR)/boot.asm \
              $(KERNEL_DIR)/int/interrupts.asm

C_SOURCES = $(KERNEL_DIR)/kernel.c \
            $(KERNEL_DIR)/mem/memory.c \
            $(KERNEL_DIR)/int/idt.c \
            $(KERNEL_DIR)/int/pic.c \
            $(KERNEL_DIR)/int/timer.c \
            $(KERNEL_DIR)/arch/syscall.c \
            $(KERNEL_DIR)/proc/scheduler.c \
            $(KERNEL_DIR)/proc/elf64.c \
            $(KERNEL_DIR)/security/sandbox.c \
            $(KERNEL_DIR)/security/ai_security.c \
            $(KERNEL_DIR)/security/syscall_security.c \
            $(KERNEL_DIR)/security/process_launcher.c \
            $(DRIVERS_DIR)/keyboard/keyboard.c \
            $(DRIVERS_DIR)/serial/serial.c \
            $(DRIVERS_DIR)/mouse/mouse.c \
            $(DRIVERS_DIR)/video/framebuffer.c \
            $(DRIVERS_DIR)/video/font.c \
            $(OS_DIR)/gui/gui.c \
            $(OS_DIR)/gui/window.c \
            $(OS_DIR)/gui/icons.c \
            $(OS_DIR)/gui/taskbar.c \
            $(OS_DIR)/gui/start_menu.c \
            $(OS_DIR)/gui/file_browser.c \
            $(OS_DIR)/terminal/terminal.c \
            $(OS_DIR)/boot/splash.c

# Object files
ASM_OBJECTS = $(patsubst %.asm,$(BUILD_DIR)/%.o,$(ASM_SOURCES))
C_OBJECTS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
OBJECTS = $(ASM_OBJECTS) $(C_OBJECTS)

# Output files
KERNEL = $(BUILD_DIR)/kernel.elf
ISO = Shadow.iso

# ============================================================================
# BUILD RULES
# ============================================================================

.PHONY: all clean iso run run-virtualbox

# Default target - build ISO
all: $(ISO)

# Create ISO image
$(ISO): $(KERNEL)
	@echo "Creating ISO image..."
	@mkdir -p $(ISO_DIR)/boot/grub
	@cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	@cp $(BOOT_DIR)/grub/grub.cfg $(ISO_DIR)/boot/grub/
	$(GRUB_MKRESCUE) -o $(ISO) $(ISO_DIR)
	@echo "✓ Shadow OS ISO created: $(ISO)"

# Link kernel
$(KERNEL): $(OBJECTS)
	@echo "Linking kernel..."
	@mkdir -p $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)
	@echo "✓ Kernel linked: $(KERNEL)"

# Compile assembly files
$(BUILD_DIR)/%.o: %.asm
	@echo "Assembling $<..."
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

# Compile C files
$(BUILD_DIR)/%.o: %.c
	@echo "Compiling $<..."
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning build files..."
	@rm -rf $(BUILD_DIR) $(ISO_DIR) $(ISO)
	@echo "✓ Clean complete"

# Run in QEMU
run: $(ISO)
	@echo "Running Shadow OS in QEMU..."
	qemu-system-x86_64 -cdrom $(ISO) -m 512M

# Run in VirtualBox (requires VM to be created)
run-virtualbox: $(ISO)
	@echo "Starting Shadow OS in VirtualBox..."
	@echo "Make sure you have created a VM named 'ShadowOS'"
	VBoxManage startvm ShadowOS

# Display help
help:
	@echo "Shadow OS Build System"
	@echo "======================"
	@echo ""
	@echo "Targets:"
	@echo "  all            - Build Shadow.iso (default)"
	@echo "  clean          - Remove build artifacts"
	@echo "  run            - Run in QEMU"
	@echo "  run-virtualbox - Run in VirtualBox"
	@echo "  help           - Show this help"
	@echo ""
	@echo "Requirements:"
	@echo "  - nasm (2.14+)"
	@echo "  - clang (with x86_64-elf target)"
	@echo "  - ld.lld (LLVM linker)"
	@echo "  - grub-mkrescue (with xorriso)"
	@echo "  - qemu-system-x86_64 (optional, for testing)"
	@echo ""
	@echo "Quick start:"
	@echo "  make           # Build ISO"
	@echo "  make run       # Test in QEMU"
