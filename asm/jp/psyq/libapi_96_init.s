.set noreorder
.set noat

.section .text.libapi_96_init,"ax",@progbits
.balign 4

.globl _96_init
_96_init:
    .word 0x240a00a0  # 8006c8f0
    .word 0x01400008  # 8006c8f4
    .word 0x24090071  # 8006c8f8
    .word 0x00000000  # 8006c8fc
