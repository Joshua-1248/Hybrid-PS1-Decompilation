.set noreorder
.set noat

.section .text.getintrmask,"ax",@progbits
.balign 4

.globl GetIntrMask
GetIntrMask:
    .word 0x3c028009  # 8006d874
    .word 0x8c427da0  # 8006d878
    .word 0x00000000  # 8006d87c
    .word 0x94420000  # 8006d880
    .word 0x03e00008  # 8006d884
    .word 0x00000000  # 8006d888
