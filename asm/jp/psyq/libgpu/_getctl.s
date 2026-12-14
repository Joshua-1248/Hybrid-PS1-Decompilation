.set noreorder
.set noat

.section .text._getctl,"ax",@progbits
.balign 4

.globl _getctl
_getctl:
    .word 0x3c01800d  # 80071c88
    .word 0x00240821  # 80071c8c
    .word 0x90227bd4  # 80071c90
    .word 0x03e00008  # 80071c94
    .word 0x00000000  # 80071c98
