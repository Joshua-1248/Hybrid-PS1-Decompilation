.set noreorder
.set noat

.section .text.libapi_read,"ax",@progbits
.balign 4

.globl read
read:
    .word 0x240a00b0  # 8006c9e0
    .word 0x01400008  # 8006c9e4
    .word 0x24090034  # 8006c9e8
    .word 0x00000000  # 8006c9ec
