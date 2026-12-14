.set noreorder
.set noat

.section .text.libapi_open,"ax",@progbits
.balign 4

.globl open
open:
    .word 0x240a00b0  # 8006c9c0
    .word 0x01400008  # 8006c9c4
    .word 0x24090032  # 8006c9c8
    .word 0x00000000  # 8006c9cc
