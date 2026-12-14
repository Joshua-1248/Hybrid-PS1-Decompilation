.set noreorder
.set noat

.section .text.libapi_bu_init,"ax",@progbits
.balign 4

.globl _bu_init
_bu_init:
    .word 0x240a00a0  # 8006c8e0
    .word 0x01400008  # 8006c8e4
    .word 0x24090070  # 8006c8e8
    .word 0x00000000  # 8006c8ec
