.set noreorder
.set noat

.section .text.setir0,"ax",@progbits
.balign 4

.globl SetIR0
SetIR0:
    .word 0x48844000  # 8006e7c4
    .word 0x03e00008  # 8006e7c8
    .word 0x00000000  # 8006e7cc
