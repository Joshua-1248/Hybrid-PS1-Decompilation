.set noreorder
.set noat

.section .text.interruptcallback,"ax",@progbits
.balign 4

.globl InterruptCallback
InterruptCallback:
    .word 0x3c028009  # 8006d740
    .word 0x8c427d98  # 8006d744
    .word 0x27bdffe8  # 8006d748
    .word 0xafbf0010  # 8006d74c
    .word 0x8c420008  # 8006d750
    .word 0x00000000  # 8006d754
    .word 0x0040f809  # 8006d758
    .word 0x00000000  # 8006d75c
    .word 0x8fbf0010  # 8006d760
    .word 0x27bd0018  # 8006d764
    .word 0x03e00008  # 8006d768
    .word 0x00000000  # 8006d76c
