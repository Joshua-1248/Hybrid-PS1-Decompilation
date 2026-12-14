.set noreorder
.set noat

.section .text.libapi_write,"ax",@progbits
.balign 4

.globl write
write:
    .word 0x240a00b0  # 8006c9f0
    .word 0x01400008  # 8006c9f4
    .word 0x24090035  # 8006c9f8
    .word 0x00000000  # 8006c9fc
