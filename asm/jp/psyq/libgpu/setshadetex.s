.set noreorder
.set noat

.section .text.setshadetex,"ax",@progbits
.balign 4

.globl SetShadeTex
SetShadeTex:
    .word 0x10a00004  # 8006f324
    .word 0x00000000  # 8006f328
    .word 0x90820007  # 8006f32c
    .word 0x0801bcd1  # 8006f330
    .word 0x34420001  # 8006f334
    .word 0x90820007  # 8006f338
    .word 0x00000000  # 8006f33c
    .word 0x304200fe  # 8006f340
    .word 0x03e00008  # 8006f344
    .word 0xa0820007  # 8006f348
