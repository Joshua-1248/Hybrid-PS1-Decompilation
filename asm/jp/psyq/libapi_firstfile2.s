.set noreorder
.set noat

.section .text.libapi_firstfile2,"ax",@progbits
.balign 4

.globl firstfile2
firstfile2:
    .word 0x240a00b0  # 8006ca20
    .word 0x01400008  # 8006ca24
    .word 0x24090042  # 8006ca28
    .word 0x00000000  # 8006ca2c
