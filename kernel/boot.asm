; boot.asm - Multiboot header and entry point for Physics OS Kernel
; NASM assembly for i686

section .multiboot
align 4
    dd 0x1BADB002          ; magic number
    dd 0x03                ; flags (bit0 = page align, bit1 = memory info)
    dd -(0x1BADB002 + 0x03) ; checksum

section .text
global start
extern kernel_main

start:
    cli                    ; disable interrupts
    mov esp, stack_top     ; set up stack
    push eax               ; pass multiboot magic
    push ebx               ; pass multiboot info pointer
    call kernel_main       ; call C kernel
    hlt                    ; halt if returned

section .bss
align 16
stack_bottom:
    resb 16384             ; 16 KB stack
stack_top:
