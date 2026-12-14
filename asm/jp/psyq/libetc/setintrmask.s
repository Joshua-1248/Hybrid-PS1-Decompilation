.set noreorder
.set noat

.section .text.setintrmask,"ax",@progbits
.balign 4

.globl SetIntrMask
SetIntrMask:
    .word 0x3c038009  # 8006d88c
    .word 0x8c637da0  # 8006d890
    .word 0x00000000  # 8006d894
    .word 0x94620000  # 8006d898
    .word 0xa4640000  # 8006d89c
    .word 0x03e00008  # 8006d8a0
    .word 0x00000000  # 8006d8a4
