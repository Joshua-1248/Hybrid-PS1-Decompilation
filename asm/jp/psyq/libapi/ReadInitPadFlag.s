.set noreorder
.set noat

.section .text.ReadInitPadFlag,"ax",@progbits
.balign 4

.globl ReadInitPadFlag
ReadInitPadFlag:
    .word 0x3c028009  # 8006cf44
    .word 0x8c426c94  # 8006cf48
    .word 0x03e00008  # 8006cf4c
    .word 0x00000000  # 8006cf50
