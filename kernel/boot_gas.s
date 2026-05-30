.code16
.globl _start
_start:
  xorw %ax,%ax
  movw %ax,%ds
  movw %ax,%es
  movw %ax,%ss
  movw ,%sp
  
  /* Save boot drive */
  movb %dl, (drive_number)

  /* Load kernel from sector 2 */
  movb , %ah    /* Read sectors */
  movb , %al    /* 16 sectors (8KB) */
  movb , %ch    /* Cylinder 0 */
  movb , %cl    /* Start sector 2 */
  movb , %dh    /* Head 0 */
  movb (drive_number), %dl
  movw , %bx  /* Load to 0x1000:0x0000 */
  movw %bx, %es
  xorw %bx,%bx
  int  
  jc   load_error

  /* Switch to protected mode */
  cli
  lgdt (gdt_desc)
  movl %cr0, %eax
  orl  , %eax
  movl %eax, %cr0
  ljmpl , 

load_error:
  movw , %si
  call print_string
  hlt

print_string:
  lodsb
  orb  %al,%al
  jz   done
  movb , %ah
  int  
  jmp  print_string
done:
  ret

err_msg: .asciz "Boot error!"

.align 16
gdt:
  .quad 0                   /* Null descriptor */
  .word 0xFFFF, 0, 0x9A00, 0x00CF  /* Code: base=0, limit=4GB */
  .word 0xFFFF, 0, 0x9200, 0x00CF  /* Data: base=0, limit=4GB */
gdt_end:
gdt_desc:
  .word gdt_end - gdt - 1
  .long gdt

drive_number: .byte 0

.code32
pmode_entry:
  movw , %ax
  movw %ax, %ds
  movw %ax, %es
  movw %ax, %ss
  movw %ax, %fs
  movw %ax, %gs
  movl , %esp

  /* Copy kernel from 0x10000 to 0x100000 (higher half later) */
  /* For now, kernel is at 0x10000 - jump there */
  ljmp , 

  .org 510
  .word 0xAA55
