.set noreorder
.set noat

.section .text.xbuild_8006e72c,"ax",@progbits
.balign 4

.globl SetTransMatrix
SetTransMatrix:
    .word 0x8c880014  # 8006e72c
    .word 0x8c890018  # 8006e730
    .word 0x8c8a001c  # 8006e734
    .word 0x48c82800  # 8006e738
    .word 0x48c93000  # 8006e73c
    .word 0x48ca3800  # 8006e740
    .word 0x03e00008  # 8006e744
    .word 0x00000000  # 8006e748
