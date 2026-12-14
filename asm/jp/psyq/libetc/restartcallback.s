.set noreorder
.set noat

.section .text.restartcallback,"ax",@progbits
.balign 4

.globl RestartCallback
RestartCallback:
    .word 0x3c028009  # 8006d834
    .word 0x8c427d98  # 8006d838
    .word 0x27bdffe8  # 8006d83c
    .word 0xafbf0010  # 8006d840
    .word 0x8c420018  # 8006d844
    .word 0x00000000  # 8006d848
    .word 0x0040f809  # 8006d84c
    .word 0x00000000  # 8006d850
    .word 0x8fbf0010  # 8006d854
    .word 0x27bd0018  # 8006d858
    .word 0x03e00008  # 8006d85c
    .word 0x00000000  # 8006d860
