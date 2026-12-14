.set noreorder
.set noat

.section .text.resetcallback,"ax",@progbits
.balign 4

.globl ResetCallback
ResetCallback:
    .word 0x3c028009  # 8006d710
    .word 0x8c427d98  # 8006d714
    .word 0x27bdffe8  # 8006d718
    .word 0xafbf0010  # 8006d71c
    .word 0x8c42000c  # 8006d720
    .word 0x00000000  # 8006d724
    .word 0x0040f809  # 8006d728
    .word 0x00000000  # 8006d72c
    .word 0x8fbf0010  # 8006d730
    .word 0x27bd0018  # 8006d734
    .word 0x03e00008  # 8006d738
    .word 0x00000000  # 8006d73c
