.set noreorder
.set noat

.section .text.stopcallback,"ax",@progbits
.balign 4

.globl StopCallback
StopCallback:
    .word 0x3c028009  # 8006d804
    .word 0x8c427d98  # 8006d808
    .word 0x27bdffe8  # 8006d80c
    .word 0xafbf0010  # 8006d810
    .word 0x8c420010  # 8006d814
    .word 0x00000000  # 8006d818
    .word 0x0040f809  # 8006d81c
    .word 0x00000000  # 8006d820
    .word 0x8fbf0010  # 8006d824
    .word 0x27bd0018  # 8006d828
    .word 0x03e00008  # 8006d82c
    .word 0x00000000  # 8006d830
