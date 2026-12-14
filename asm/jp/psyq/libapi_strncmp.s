.set noreorder
.set noat

.section .text.libapi_strncmp,"ax",@progbits
.balign 4

.globl strncmp
strncmp:
    .word 0x240a00a0  # 80084d28
    .word 0x01400008  # 80084d2c
    .word 0x24090018  # 80084d30
    .word 0x00000000  # 80084d34
