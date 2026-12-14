.set noreorder
.set noat

.section .text.vsynccallbacks,"ax",@progbits
.balign 4

.globl VSyncCallbacks
VSyncCallbacks:
    .word 0x3c028009  # 8006d7d4
    .word 0x8c427d98  # 8006d7d8
    .word 0x27bdffe8  # 8006d7dc
    .word 0xafbf0010  # 8006d7e0
    .word 0x8c420014  # 8006d7e4
    .word 0x00000000  # 8006d7e8
    .word 0x0040f809  # 8006d7ec
    .word 0x00000000  # 8006d7f0
    .word 0x8fbf0010  # 8006d7f4
    .word 0x27bd0018  # 8006d7f8
    .word 0x03e00008  # 8006d7fc
    .word 0x00000000  # 8006d800
