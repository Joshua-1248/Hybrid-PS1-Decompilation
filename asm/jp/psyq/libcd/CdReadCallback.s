.set noreorder
.set noat

.section .text.CdReadCallback,"ax",@progbits
.balign 4

.globl CdReadCallback
CdReadCallback:
    .word 0x3c02800a  # 80084c88
    .word 0x8c42d004  # 80084c8c
    .word 0x3c01800a  # 80084c90
    .word 0xac24d004  # 80084c94
    .word 0x03e00008  # 80084c98
    .word 0x00000000  # 80084c9c
