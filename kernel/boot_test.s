.code16
.globl _start
_start:
  movw $0x0e41, %ax
  int $0x10
  .org 510
  .word 0xaa55
