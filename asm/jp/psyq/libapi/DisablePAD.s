.set noreorder
.set noat

.section .text.DisablePAD,"ax",@progbits
.balign 4

.globl DisablePAD
DisablePAD:
    .word 0x3c09800a  # 8006d2c8
    .word 0x8d29e6e0  # 8006d2cc
    .word 0x00000000  # 8006d2d0
    .word 0x01200008  # 8006d2d4
    .word 0x00000000  # 8006d2d8
