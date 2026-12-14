.set noreorder
.set noat

.section .text.vsynccallback,"ax",@progbits
.balign 4

.globl VSyncCallback
VSyncCallback:
    .word 0x27bdffe8  # 8006d7a0
    .word 0x3c028009  # 8006d7a4
    .word 0x8c427d98  # 8006d7a8
    .word 0x00802821  # 8006d7ac
    .word 0xafbf0010  # 8006d7b0
    .word 0x8c420014  # 8006d7b4
    .word 0x00000000  # 8006d7b8
    .word 0x0040f809  # 8006d7bc
    .word 0x24040004  # 8006d7c0
    .word 0x8fbf0010  # 8006d7c4
    .word 0x27bd0018  # 8006d7c8
    .word 0x03e00008  # 8006d7cc
    .word 0x00000000  # 8006d7d0
