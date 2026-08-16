; Multiboot header for GRUB
section .multiboot
    align 4
    dd 0x1BADB002          ; Magic number
    dd 0x00000000          ; Flags
    dd -(0x1BADB002 + 0x0) ; Checksum

section .text
global _start
extern kernel_main

_start:
    cli                    ; Disable interrupts
    mov esp, stack_top     ; Set up stack
    call kernel_main       ; Call kernel
    jmp $                  ; Infinite loop if kernel returns

section .bss
    align 16
    stack_bottom:
        resb 4096          ; 4KB stack
    stack_top:
