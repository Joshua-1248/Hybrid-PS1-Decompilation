.set noreorder
.set noat

.section .text.setszfifo4,"ax",@progbits
.balign 4

.globl SetSZfifo4
SetSZfifo4:
    .word 0x48848000  # 8006e7e4
    .word 0x48858800  # 8006e7e8
    .word 0x48869000  # 8006e7ec
    .word 0x48879800  # 8006e7f0
    .word 0x03e00008  # 8006e7f4
    .word 0x00000000  # 8006e7f8
