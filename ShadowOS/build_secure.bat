@echo off
REM Build Shadow OS kernel with Security Features using WSL

echo.
echo ========================================
echo   SHADOW OS - Building Secure Kernel
echo ========================================
echo.

echo [1/3] Cleaning old build...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && rm -rf build && mkdir -p build/boot build/kernel/mem build/kernel/int build/kernel/arch build/kernel/proc build/kernel/security build/drivers/keyboard build/drivers/serial build/drivers/mouse build/drivers/video build/os/gui build/os/terminal build/os/boot"

echo.
echo [2/3] Compiling kernel with security features...

REM Assembly files
echo   - Assembling boot.asm...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && nasm -f elf64 boot/boot.asm -o build/boot/boot.o"

echo   - Assembling interrupts.asm...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && nasm -f elf64 kernel/int/interrupts.asm -o build/kernel/int/interrupts.o"

REM Kernel core
echo   - Compiling kernel.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/kernel.c -o build/kernel/kernel.o"

echo   - Compiling memory.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/mem/memory.c -o build/kernel/mem/memory.o"

REM Interrupts
echo   - Compiling idt.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/int/idt.c -o build/kernel/int/idt.o"

echo   - Compiling pic.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/int/pic.c -o build/kernel/int/pic.o"

echo   - Compiling timer.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/int/timer.c -o build/kernel/int/timer.o"

REM System calls
echo   - Compiling syscall.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/arch/syscall.c -o build/kernel/arch/syscall.o"

REM Process management
echo   - Compiling scheduler.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/proc/scheduler.c -o build/kernel/proc/scheduler.o"

echo   - Compiling elf64.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/proc/elf64.c -o build/kernel/proc/elf64.o"

REM SECURITY MODULES (NEW!)
echo   - Compiling sandbox.c (VFS Jail)...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/security/sandbox.c -o build/kernel/security/sandbox.o"

echo   - Compiling ai_security.c (RL Agent)...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/security/ai_security.c -o build/kernel/security/ai_security.o"

echo   - Compiling syscall_security.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/security/syscall_security.c -o build/kernel/security/syscall_security.o"

echo   - Compiling process_launcher.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/security/process_launcher.c -o build/kernel/security/process_launcher.o"

REM Drivers
echo   - Compiling keyboard.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/keyboard/keyboard.c -o build/drivers/keyboard/keyboard.o"

echo   - Compiling serial.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/serial/serial.c -o build/drivers/serial/serial.o"

echo   - Compiling mouse.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/mouse/mouse.c -o build/drivers/mouse/mouse.o"

echo   - Compiling framebuffer.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/video/framebuffer.c -o build/drivers/video/framebuffer.o"

echo   - Compiling font.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/video/font.c -o build/drivers/video/font.o"

REM OS components
echo   - Compiling gui.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/gui/gui.c -o build/os/gui/gui.o"

echo   - Compiling window.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/gui/window.c -o build/os/gui/window.o"

echo   - Compiling icons.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/gui/icons.c -o build/os/gui/icons.o"

echo   - Compiling terminal.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/terminal/terminal.c -o build/os/terminal/terminal.o"

echo   - Compiling splash.c...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/boot/splash.c -o build/os/boot/splash.o"

echo.
echo   - Linking kernel with security modules...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && ld -T linker.ld -nostdlib -m elf_x86_64 -o build/kernel.elf build/boot/boot.o build/kernel/int/interrupts.o build/kernel/kernel.o build/kernel/mem/memory.o build/kernel/int/idt.o build/kernel/int/pic.o build/kernel/int/timer.o build/kernel/arch/syscall.o build/kernel/proc/scheduler.o build/kernel/proc/elf64.o build/kernel/security/sandbox.o build/kernel/security/ai_security.o build/kernel/security/syscall_security.o build/kernel/security/process_launcher.o build/drivers/keyboard/keyboard.o build/drivers/serial/serial.o build/drivers/mouse/mouse.o build/drivers/video/framebuffer.o build/drivers/video/font.o build/os/gui/gui.o build/os/gui/window.o build/os/gui/icons.o build/os/terminal/terminal.o build/os/boot/splash.o"

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ========================================
    echo   COMPILATION FAILED!
    echo ========================================
    pause
    exit /b 1
)

echo.
echo   Verifying kernel...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && file build/kernel.elf && ls -lh build/kernel.elf"

echo.
echo [3/3] Creating bootable ISO...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && ./create_iso.sh"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo   BUILD SUCCESSFUL!
    echo ========================================
    echo.
    echo   Kernel: build\kernel.elf
    echo   ISO:    Shadow.iso
    echo.
    echo   Security Features Enabled:
    echo   - VFS Jail (Folder Sandboxing)
    echo   - AI Security Agent (RL-based)
    echo   - Secure System Calls
    echo   - Process Launcher
    echo.
    echo   To run: 
    echo   ^& "C:\Program Files\qemu\qemu-system-x86_64.exe" -cdrom Shadow.iso -m 512M -boot d
    echo.
) else (
    echo.
    echo ========================================
    echo   ISO CREATION FAILED!
    echo ========================================
    echo.
)

pause
