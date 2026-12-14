.set noreorder
.set noat

.section .text.libapi_lseek,"ax",@progbits
.balign 4

.globl lseek
lseek:
    .word 0x240a00b0  # 8006c9d0
    .word 0x01400008  # 8006c9d4
    .word 0x24090033  # 8006c9d8
    .word 0x00000000  # 8006c9dc
