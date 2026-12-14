.set noreorder
.set noat

.section .text.libapi_strcmp,"ax",@progbits
.balign 4

.globl strcmp
strcmp:
    .word 0x240a00a0  # 80084d18
    .word 0x01400008  # 80084d1c
    .word 0x24090017  # 80084d20
    .word 0x00000000  # 80084d24
