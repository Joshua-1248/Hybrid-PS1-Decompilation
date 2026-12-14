.set noreorder
.set noat

.section .text.setsxsyfifo,"ax",@progbits
.balign 4

.globl SetSXSYfifo
SetSXSYfifo:
    .word 0x48846000  # 8006e7fc
    .word 0x48856800  # 8006e800
    .word 0x48867000  # 8006e804
    .word 0x03e00008  # 8006e808
    .word 0x00000000  # 8006e80c
