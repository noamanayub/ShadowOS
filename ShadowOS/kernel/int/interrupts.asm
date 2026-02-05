; ============================================================================
; SHADOW OS INTERRUPT STUBS
; ============================================================================
; SIMPLE EXPLANATION: These are the first responders for interrupts.
; When an interrupt happens, CPU jumps to one of these stubs, which then
; calls the C handler.
; ============================================================================

bits 64
section .text

extern interrupt_handler_common

; Macro for ISRs without error code
%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    push 0                    ; Push dummy error code
    push %1                   ; Push interrupt number
    jmp isr_common_stub
%endmacro

; Macro for ISRs with error code
%macro ISR_ERRCODE 1
global isr%1
isr%1:
    push %1                   ; Push interrupt number (error code already pushed by CPU)
    jmp isr_common_stub
%endmacro

; Macro for IRQs
%macro IRQ 2
global irq%1
irq%1:
    push 0                    ; Push dummy error code
    push %2                   ; Push interrupt number
    jmp isr_common_stub
%endmacro

; CPU Exception handlers (0-31)
ISR_NOERRCODE 0              ; Divide by zero
ISR_NOERRCODE 1              ; Debug
ISR_NOERRCODE 2              ; Non-maskable interrupt
ISR_NOERRCODE 3              ; Breakpoint
ISR_NOERRCODE 4              ; Overflow
ISR_NOERRCODE 5              ; Bound range exceeded
ISR_NOERRCODE 6              ; Invalid opcode
ISR_NOERRCODE 7              ; Device not available
ISR_ERRCODE   8              ; Double fault
ISR_NOERRCODE 9              ; Coprocessor segment overrun
ISR_ERRCODE   10             ; Invalid TSS
ISR_ERRCODE   11             ; Segment not present
ISR_ERRCODE   12             ; Stack-segment fault
ISR_ERRCODE   13             ; General protection fault
ISR_ERRCODE   14             ; Page fault
ISR_NOERRCODE 15             ; Reserved
ISR_NOERRCODE 16             ; x87 floating-point exception
ISR_ERRCODE   17             ; Alignment check
ISR_NOERRCODE 18             ; Machine check
ISR_NOERRCODE 19             ; SIMD floating-point exception
ISR_NOERRCODE 20             ; Virtualization exception
ISR_NOERRCODE 21             ; Reserved
ISR_NOERRCODE 22             ; Reserved
ISR_NOERRCODE 23             ; Reserved
ISR_NOERRCODE 24             ; Reserved
ISR_NOERRCODE 25             ; Reserved
ISR_NOERRCODE 26             ; Reserved
ISR_NOERRCODE 27             ; Reserved
ISR_NOERRCODE 28             ; Reserved
ISR_NOERRCODE 29             ; Reserved
ISR_ERRCODE   30             ; Security exception
ISR_NOERRCODE 31             ; Reserved

; IRQ handlers (32-47)
IRQ 0, 32                    ; Timer
IRQ 1, 33                    ; Keyboard
IRQ 2, 34
IRQ 3, 35
IRQ 4, 36
IRQ 5, 37
IRQ 6, 38
IRQ 7, 39
IRQ 8, 40
IRQ 9, 41
IRQ 10, 42
IRQ 11, 43
IRQ 12, 44
IRQ 13, 45
IRQ 14, 46
IRQ 15, 47

; Common ISR stub - saves state and calls C handler
isr_common_stub:
    ; Save all registers
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    
    ; Get interrupt number (from stack)
    mov rdi, [rsp + 120]      ; Interrupt number is 15 * 8 bytes up
    
    ; Call C handler
    call interrupt_handler_common
    
    ; Restore all registers
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    
    ; Clean up error code and interrupt number
    add rsp, 16
    
    ; Return from interrupt
    iretq
