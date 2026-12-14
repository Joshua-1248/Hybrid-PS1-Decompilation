.set noreorder
.set noat

.section .text.libapi_memcpy,"ax",@progbits
.balign 4

.globl memcpy
memcpy:
    .word 0x240a00a0  # 80084d58
    .word 0x01400008  # 80084d5c
    .word 0x2409002a  # 80084d60
    .word 0x00000000  # 80084d64
