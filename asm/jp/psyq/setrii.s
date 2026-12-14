.set noreorder
.set noat

.section .text.setrii,"ax",@progbits
.balign 4

.globl SetRii
SetRii:
    .word 0x48c40000  # 8006e810
    .word 0x48c51000  # 8006e814
    .word 0x48c62000  # 8006e818
    .word 0x03e00008  # 8006e81c
    .word 0x00000000  # 8006e820
