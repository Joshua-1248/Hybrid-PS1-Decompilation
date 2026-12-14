.set noreorder
.set noat

.section .text._ctl,"ax",@progbits
.balign 4

.globl _ctl
_ctl:
    .word 0x3c02800a  # 80071c60
    .word 0x8c42c244  # 80071c64
    .word 0x00000000  # 80071c68
    .word 0xac440000  # 80071c6c
    .word 0x00041602  # 80071c70
    .word 0x3c01800d  # 80071c74
    .word 0x00220821  # 80071c78
    .word 0xa0247bd4  # 80071c7c
    .word 0x03e00008  # 80071c80
    .word 0x00000000  # 80071c84
