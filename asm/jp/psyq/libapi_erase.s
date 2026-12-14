.set noreorder
.set noat

.section .text.libapi_erase,"ax",@progbits
.balign 4

.globl erase
erase:
    .word 0x240a00b0  # 8006ca40
    .word 0x01400008  # 8006ca44
    .word 0x24090045  # 8006ca48
    .word 0x00000000  # 8006ca4c
