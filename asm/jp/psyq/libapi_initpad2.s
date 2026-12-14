.set noreorder
.set noat

.section .text.libapi_initpad2,"ax",@progbits
.balign 4

.globl InitPAD2
InitPAD2:
    .word 0x240a00b0  # 8006d254
    .word 0x01400008  # 8006d258
    .word 0x24090012  # 8006d25c
    .word 0x00000000  # 8006d260
