.set noreorder
.set noat

.section .text.libapi_strcpy,"ax",@progbits
.balign 4

.globl strcpy
strcpy:
    .word 0x240a00a0  # 80084d38
    .word 0x01400008  # 80084d3c
    .word 0x24090019  # 80084d40
    .word 0x00000000  # 80084d44
