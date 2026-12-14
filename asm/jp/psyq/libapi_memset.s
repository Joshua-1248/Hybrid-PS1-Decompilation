.set noreorder
.set noat

.section .text.libapi_memset,"ax",@progbits
.balign 4

.globl memset
memset:
    .word 0x240a00a0  # 80084d68
    .word 0x01400008  # 80084d6c
    .word 0x2409002b  # 80084d70
    .word 0x00000000  # 80084d74
