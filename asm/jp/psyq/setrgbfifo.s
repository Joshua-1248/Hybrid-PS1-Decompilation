.set noreorder
.set noat

.section .text.setrgbfifo,"ax",@progbits
.balign 4

.globl SetRGBfifo
SetRGBfifo:
    .word 0xc8940000  # 8006e79c
    .word 0xc8b50000  # 8006e7a0
    .word 0xc8d60000  # 8006e7a4
    .word 0x03e00008  # 8006e7a8
    .word 0x00000000  # 8006e7ac
