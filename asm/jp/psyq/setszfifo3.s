.set noreorder
.set noat

.section .text.setszfifo3,"ax",@progbits
.balign 4

.globl SetSZfifo3
SetSZfifo3:
    .word 0x48848800  # 8006e7d0
    .word 0x48859000  # 8006e7d4
    .word 0x48869800  # 8006e7d8
    .word 0x03e00008  # 8006e7dc
    .word 0x00000000  # 8006e7e0
