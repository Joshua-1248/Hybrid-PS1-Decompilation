.set noreorder
.set noat

.section .text.libapi_exit,"ax",@progbits
.balign 4

.globl exit
exit:
    .word 0x240a00b0  # 80084cb8
    .word 0x01400008  # 80084cbc
    .word 0x24090038  # 80084cc0
    .word 0x00000000  # 80084cc4
