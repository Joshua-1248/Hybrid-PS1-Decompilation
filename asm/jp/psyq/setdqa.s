.set noreorder
.set noat

.section .text.setdqa,"ax",@progbits
.balign 4

.globl SetDQA
SetDQA:
    .word 0x48c4d800  # 8006e844
    .word 0x03e00008  # 8006e848
    .word 0x00000000  # 8006e84c
