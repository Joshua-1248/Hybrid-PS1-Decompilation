.set noreorder
.set noat

.section .text.libapi_startpad2,"ax",@progbits
.balign 4

.globl StartPAD2
StartPAD2:
    .word 0x240a00b0  # 8006d264
    .word 0x01400008  # 8006d268
    .word 0x24090013  # 8006d26c
    .word 0x00000000  # 8006d270
