.set noreorder
.set noat

.section .text.setdata32,"ax",@progbits
.balign 4

.globl SetData32
SetData32:
    .word 0x4884f000  # 8006e838
    .word 0x03e00008  # 8006e83c
    .word 0x00000000  # 8006e840
