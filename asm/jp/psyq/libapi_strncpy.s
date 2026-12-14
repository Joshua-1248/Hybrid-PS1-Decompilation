.set noreorder
.set noat

.section .text.libapi_strncpy,"ax",@progbits
.balign 4

.globl strncpy
strncpy:
    .word 0x240a00a0  # 80084d48
    .word 0x01400008  # 80084d4c
    .word 0x2409001a  # 80084d50
    .word 0x00000000  # 80084d54
