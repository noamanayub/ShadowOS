/* SHADOW OS 64-BIT LINKER SCRIPT */

ENTRY(_start)

SECTIONS
{
    /* Kernel starts at 1MB */
    . = 1M;
    
    kernel_start = .;
    
    /* Boot section with multiboot header and early boot code */
    .boot : ALIGN(4K)
    {
        *(.multiboot)
        *(.boot)
    }
    
    /* Read-only code */
    .text : ALIGN(4K)
    {
        *(.text)
    }
    
    /* Read-only data */
    .rodata : ALIGN(4K)
    {
        *(.rodata*)
    }
    
    /* Read-write data */
    .data : ALIGN(4K)
    {
        *(.data)
    }
    
    /* BSS (uninitialized data) */
    .bss : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }
    
    kernel_end = .;
    
    /* Heap starts after kernel */
    _end = .;
}
