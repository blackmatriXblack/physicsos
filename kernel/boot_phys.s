.code16
.globl _start

_start:
    /* Set up segments and stack */
    xorw %ax, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movw $0x7C00, %sp

    /* Save boot drive */
    movb %dl, 0x7C00 + drive_number

    /* Load kernel from disk - INT 13h AH=02h */
    movb 0x7C00 + kernel_sectors, %al
    movb %al, 0x7C00 + tmp_byte
    movb $0x02, %ah
    movb $0x00, %ch
    movb $0x02, %cl
    movb $0x00, %dh
    movb 0x7C00 + drive_number, %dl
    movw $0x1000, %bx
    movw %bx, %es
    xorw %bx, %bx
    movb 0x7C00 + tmp_byte, %al
    int  $0x13
    jc   disk_error

    /* Enable A20 gate */
    call enable_a20

    /* Load GDT */
    lgdt 0x7C00 + gdt_desc

    /* Switch to protected mode */
    movl %cr0, %eax
    orl  $1, %eax
    movl %eax, %cr0

    /* Far jump to 32-bit code */
    ljmp $0x08, $0x7C00 + pmode32

enable_a20:
    movw $0x2401, %ax
    int  $0x15
    jnc  a20_done
    cli
    call  wait_input
    movb  $0xD1, %al
    outb  %al, $0x64
    call  wait_input
    movb  $0xDF, %al
    outb  %al, $0x60
    call  wait_output
a20_done:
    sti
    ret

wait_input:
    inb   $0x64, %al
    testb $2, %al
    jnz   wait_input
    ret

wait_output:
    inb   $0x64, %al
    testb $1, %al
    jz    wait_output
    ret

disk_error:
    movw $0x7C00 + err_msg, %si
    call puts16
    hlt

puts16:
    lodsb
    orb   %al, %al
    jz    puts_done
    movb  $0x0E, %ah
    int   $0x10
    jmp   puts16
puts_done:
    ret

err_msg: .asciz "Disk load error!"

/* GDT */
.align 4
gdt_start:
    .quad 0
gdt_code:
    .word 0xFFFF, 0, 0x9A00, 0x00CF
gdt_data:
    .word 0xFFFF, 0, 0x9200, 0x00CF
gdt_end:

gdt_desc:
    .word gdt_end - gdt_start - 1
    .long 0x7C00 + gdt_start

kernel_sectors: .byte 0
drive_number:   .byte 0
tmp_byte:       .byte 0

/* 32-bit protected mode entry */
.code32
pmode32:
    /* Disable interrupts - no IDT set up */
    cli

    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movl $0x7FFF0, %esp

    /* Jump to kernel at 0x10000 */
    ljmp $0x08, $0x10000

/* Boot signature */
.org 510
.word 0xAA55
