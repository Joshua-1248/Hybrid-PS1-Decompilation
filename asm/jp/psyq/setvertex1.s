.set noreorder
.set noat

.section .text.setvertex1,"ax",@progbits
.balign 4

.globl SetVertex1
SetVertex1:
    .word 0xc8820000  # 8006e75c
    .word 0xc8830004  # 8006e760
    .word 0x03e00008  # 8006e764
    .word 0x00000000  # 8006e768
