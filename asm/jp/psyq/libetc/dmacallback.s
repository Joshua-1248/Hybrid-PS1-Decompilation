.set noreorder
.set noat

.section .text.dmacallback,"ax",@progbits
.balign 4

.globl DMACallback
DMACallback:
    .word 0x3c028009  # 8006d770
    .word 0x8c427d98  # 8006d774
    .word 0x27bdffe8  # 8006d778
    .word 0xafbf0010  # 8006d77c
    .word 0x8c420004  # 8006d780
    .word 0x00000000  # 8006d784
    .word 0x0040f809  # 8006d788
    .word 0x00000000  # 8006d78c
    .word 0x8fbf0010  # 8006d790
    .word 0x27bd0018  # 8006d794
    .word 0x03e00008  # 8006d798
    .word 0x00000000  # 8006d79c
