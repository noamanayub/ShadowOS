; boot.asm - Multiboot2 64-bit bootloader for Shadow OS
; Assembles with NASM

BITS 32

; Multiboot2 Header Constants
MULTIBOOT2_MAGIC        equ 0xE85250D6
ARCHITECTURE            equ 0           ; i386 protected mode
HEADER_LENGTH           equ multiboot_header_end - multiboot_header
CHECKSUM                equ -(MULTIBOOT2_MAGIC + ARCHITECTURE + HEADER_LENGTH)

; Multiboot2 Tag Types
MULTIBOOT_TAG_END       equ 0
MULTIBOOT_TAG_INFO_REQ  equ 1
MULTIBOOT_TAG_FRAMEBUFFER equ 5

; ----------------------------------------------------------------------------
; Multiboot2 Header - Must be in first 32KB of kernel and 8-byte aligned
; ----------------------------------------------------------------------------
section .multiboot
align 8
multiboot_header:
    dd MULTIBOOT2_MAGIC
    dd ARCHITECTURE
    dd HEADER_LENGTH
    dd CHECKSUM

    ; Information Request Tag
    align 8
info_request_tag_start:
    dw MULTIBOOT_TAG_INFO_REQ   ; type
    dw 0                         ; flags
    dd info_request_tag_end - info_request_tag_start  ; size
    dd 8                         ; Request framebuffer info (type 8)
info_request_tag_end:

    ; Framebuffer Tag - Request specific resolution
    align 8
framebuffer_tag_start:
    dw MULTIBOOT_TAG_FRAMEBUFFER ; type = 5
    dw 0                          ; flags (not optional - REQUIRED)
    dd framebuffer_tag_end - framebuffer_tag_start  ; size
    dd 1024                       ; width
    dd 768                        ; height
    dd 32                         ; depth (bits per pixel)
framebuffer_tag_end:

    ; End Tag
    align 8
    dw MULTIBOOT_TAG_END         ; type
    dw 0                         ; flags
    dd 8                         ; size
multiboot_header_end:

; ----------------------------------------------------------------------------
; Data Section - Store Multiboot2 info BEFORE mode switching
; ----------------------------------------------------------------------------
section .data
align 8
global multiboot2_magic
global multiboot2_info

multiboot2_magic: dq 0  ; Will store EAX (magic)
multiboot2_info:  dq 0  ; Will store EBX (info structure pointer)

; ----------------------------------------------------------------------------
; BSS Section - Page tables and stack
; ----------------------------------------------------------------------------
section .bss
align 4096
pml4_table:
    resb 4096
pdp_table:
    resb 4096
pd_table_low:
    resb 4096
pd_table_high:
    resb 4096

stack_bottom:
    resb 16384  ; 16KB stack
stack_top:

; ----------------------------------------------------------------------------
; Boot Code - Start in 32-bit protected mode
; ----------------------------------------------------------------------------
section .text
global _start
extern kernel_main

_start:
    ; CRITICAL: Save Multiboot2 registers IMMEDIATELY before they're destroyed
    mov [multiboot2_magic], eax
    mov [multiboot2_info], ebx

    ; Set up initial stack (32-bit)
    mov esp, stack_top

    ; Verify CPU supports required features
    call check_cpuid
    call check_long_mode

    ; Set up paging for long mode
    call setup_page_tables
    call enable_paging

    ; Load 64-bit GDT
    lgdt [gdt64.pointer]

    ; Far jump to 64-bit code segment
    jmp gdt64.code:long_mode_start

; ----------------------------------------------------------------------------
; CPU Feature Detection
; ----------------------------------------------------------------------------
check_cpuid:
    ; Try to flip ID bit (bit 21) in EFLAGS
    pushfd
    pop eax
    mov ecx, eax
    xor eax, 1 << 21
    push eax
    popfd
    pushfd
    pop eax
    push ecx
    popfd
    cmp eax, ecx
    je .no_cpuid
    ret
.no_cpuid:
    mov al, 'C'
    jmp error

check_long_mode:
    ; Check for extended CPUID
    mov eax, 0x80000000
    cpuid
    cmp eax, 0x80000001
    jb .no_long_mode

    ; Check for long mode bit
    mov eax, 0x80000001
    cpuid
    test edx, 1 << 29
    jz .no_long_mode
    ret
.no_long_mode:
    mov al, 'L'
    jmp error

; ----------------------------------------------------------------------------
; Page Table Setup - Identity map first 2GB + high memory for framebuffer
; ----------------------------------------------------------------------------
setup_page_tables:
    ; Clear all page tables
    mov edi, pml4_table
    mov ecx, 4 * 4096 / 4  ; Clear 4 page tables
    xor eax, eax
    rep stosd

    ; PML4[0] -> PDP (covers 0-512GB)
    mov eax, pdp_table
    or eax, 0b11  ; Present + Writable
    mov [pml4_table], eax

    ; PDP[0] -> PD_LOW (covers 0-1GB)
    mov eax, pd_table_low
    or eax, 0b11
    mov [pdp_table], eax

    ; PDP[1] -> PD_LOW (covers 1-2GB, reuse same table)
    mov [pdp_table + 8], eax
    
    ; PDP[3] -> PD_HIGH (covers 3-4GB for framebuffer at ~0xFD000000)
    mov eax, pd_table_high
    or eax, 0b11
    mov [pdp_table + 24], eax

    ; Map low memory: 0-1GB using 2MB pages in pd_table_low
    mov ecx, 512  ; 512 entries * 2MB = 1GB
    mov eax, 0x83  ; Present + Writable + Huge Page
    mov edi, pd_table_low
.map_low:
    mov [edi], eax
    add eax, 0x200000  ; 2MB
    add edi, 8
    loop .map_low

    ; Map high memory: 3-4GB using 2MB pages in pd_table_high
    mov ecx, 512  ; 512 entries * 2MB = 1GB
    mov eax, 0xC0000000  ; Start at 3GB
    or eax, 0x83  ; Present + Writable + Huge Page
    mov edi, pd_table_high
.map_high:
    mov [edi], eax
    add eax, 0x200000  ; 2MB
    add edi, 8
    loop .map_high

    ret

; ----------------------------------------------------------------------------
; Enable Long Mode
; ----------------------------------------------------------------------------
enable_paging:
    ; Load PML4 into CR3
    mov eax, pml4_table
    mov cr3, eax

    ; Enable PAE in CR4
    mov eax, cr4
    or eax, 1 << 5
    mov cr4, eax

    ; Set Long Mode bit in EFER MSR
    mov ecx, 0xC0000080
    rdmsr
    or eax, 1 << 8
    wrmsr

    ; Enable paging in CR0
    mov eax, cr0
    or eax, 1 << 31
    mov cr0, eax

    ret

; ----------------------------------------------------------------------------
; Error Handler
; ----------------------------------------------------------------------------
error:
    ; Print error character to VGA text mode at 0xB8000
    mov dword [0xB8000], 0x4F524F45  ; 'ER' in red
    mov byte [0xB8002], al
    hlt

; ----------------------------------------------------------------------------
; 64-bit GDT
; ----------------------------------------------------------------------------
section .rodata
gdt64:
    dq 0  ; Null descriptor
.code: equ $ - gdt64
    dq (1<<43) | (1<<44) | (1<<47) | (1<<53)  ; Code segment (64-bit)
.data: equ $ - gdt64
    dq (1<<44) | (1<<47)  ; Data segment
.pointer:
    dw $ - gdt64 - 1
    dq gdt64

; ----------------------------------------------------------------------------
; 64-bit Code - Long Mode Entry Point
; ----------------------------------------------------------------------------
BITS 64
section .text
long_mode_start:
    ; Clear segment registers
    mov ax, 0
    mov ss, ax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    ; Set up 64-bit stack
    mov rsp, stack_top

    ; Load saved Multiboot2 parameters (System V AMD64 ABI)
    mov rdi, [multiboot2_magic]  ; First argument: magic
    mov rsi, [multiboot2_info]   ; Second argument: info pointer

    ; Call C kernel
    call kernel_main

    ; If kernel returns, halt
.halt:
    cli
    hlt
    jmp .halt
