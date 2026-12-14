.set noreorder
.set noat

.section .text.libapi_strcat,"ax",@progbits
.balign 4

.globl strcat
strcat:
    .word 0x240a00a0  # 80084d08
    .word 0x01400008  # 80084d0c
    .word 0x24090015  # 80084d10
    .word 0x00000000  # 80084d14
