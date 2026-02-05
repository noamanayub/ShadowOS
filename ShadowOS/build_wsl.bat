@echo off
REM Build Shadow OS kernel using WSL Ubuntu for proper ELF format

echo.
echo ========================================
echo   SHADOW OS - Building Kernel
echo ========================================
echo.

echo [1/2] Cleaning old build...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && rm -rf build && mkdir -p build"

echo [2/2] Building kernel with proper ELF linker...
C:\msys64\msys2_shell.cmd -mingw64 -defterm -no-start -c "cd '/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && make clean"

echo.
echo Compiling...
C:\msys64\msys2_shell.cmd -mingw64 -defterm -no-start -c "cd '/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && nasm -f elf64 boot/boot.asm -o build/boot/boot.o && nasm -f elf64 kernel/int/interrupts.asm -o build/kernel/int/interrupts.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/kernel.c -o build/kernel/kernel.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/mem/memory.c -o build/kernel/mem/memory.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/int/idt.c -o build/kernel/int/idt.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/int/pic.c -o build/kernel/int/pic.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/int/timer.c -o build/kernel/int/timer.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/arch/syscall.c -o build/kernel/arch/syscall.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/proc/scheduler.c -o build/kernel/proc/scheduler.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c kernel/proc/elf64.c -o build/kernel/proc/elf64.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/keyboard/keyboard.c -o build/drivers/keyboard/keyboard.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/video/framebuffer.c -o build/drivers/video/framebuffer.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c drivers/video/font.c -o build/drivers/video/font.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/gui/gui.c -o build/os/gui/gui.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/gui/window.c -o build/os/gui/window.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/gui/icons.c -o build/os/gui/icons.o && clang --target=x86_64-elf -ffreestanding -fno-stack-protector -mno-red-zone -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -O2 -c os/terminal/terminal.c -o build/os/terminal/terminal.o"

echo.
echo Linking with WSL ld...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && ld -T linker.ld -nostdlib -m elf_x86_64 -o build/kernel.elf build/boot/boot.o build/kernel/int/interrupts.o build/kernel/kernel.o build/kernel/mem/memory.o build/kernel/int/idt.o build/kernel/int/pic.o build/kernel/int/timer.o build/kernel/arch/syscall.o build/kernel/proc/scheduler.o build/kernel/proc/elf64.o build/drivers/keyboard/keyboard.o build/drivers/video/framebuffer.o build/drivers/video/font.o build/os/gui/gui.o build/os/gui/window.o build/os/gui/icons.o build/os/terminal/terminal.o"

echo.
echo Verifying kernel...
wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && file build/kernel.elf && ls -lh build/kernel.elf"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo   BUILD SUCCESSFUL!
    echo ========================================
    echo.
    echo Kernel: build\kernel.elf
    echo.
    echo Next: Create ISO and boot
    echo   wsl bash -c "cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS' && grub-mkrescue -o Shadow.iso iso/"
    echo.
) else (
    echo.
    echo ========================================
    echo   BUILD FAILED!
    echo ========================================
    echo.
)

pause
