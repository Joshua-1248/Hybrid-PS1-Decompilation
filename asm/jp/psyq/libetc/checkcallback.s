.set noreorder
.set noat

.section .text.checkcallback,"ax",@progbits
.balign 4

.globl CheckCallback
CheckCallback:
    .word 0x3c028009  # 8006d864
    .word 0x94426d12  # 8006d868
    .word 0x03e00008  # 8006d86c
    .word 0x00000000  # 8006d870
