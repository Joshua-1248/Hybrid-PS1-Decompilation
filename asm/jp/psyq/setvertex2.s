.set noreorder
.set noat

.section .text.setvertex2,"ax",@progbits
.balign 4

.globl SetVertex2
SetVertex2:
    .word 0xc8840000  # 8006e76c
    .word 0xc8850004  # 8006e770
    .word 0x03e00008  # 8006e774
    .word 0x00000000  # 8006e778
