.set noreorder
.set noat

.section .text.libapi_strlen,"ax",@progbits
.balign 4

.globl strlen
strlen:
    .word 0x240a00a0  # 800855e4
    .word 0x01400008  # 800855e8
    .word 0x2409001b  # 800855ec
    .word 0x00000000  # 800855f0
