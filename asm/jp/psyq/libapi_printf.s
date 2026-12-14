.set noreorder
.set noat

.section .text.libapi_printf,"ax",@progbits
.balign 4

.globl printf
printf:
    .word 0x240a00a0  # 80084d78
    .word 0x01400008  # 80084d7c
    .word 0x2409003f  # 80084d80
    .word 0x00000000  # 80084d84
