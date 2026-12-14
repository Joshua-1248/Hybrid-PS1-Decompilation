.set noreorder
.set noat

.section .text.setvertex0,"ax",@progbits
.balign 4

.globl SetVertex0
SetVertex0:
    .word 0xc8800000  # 8006e74c
    .word 0xc8810004  # 8006e750
    .word 0x03e00008  # 8006e754
    .word 0x00000000  # 8006e758
