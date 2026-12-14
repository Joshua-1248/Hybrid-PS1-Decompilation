.set noreorder
.set noat

.section .text.libapi_close,"ax",@progbits
.balign 4

.globl close
close:
    .word 0x240a00b0  # 8006ca00
    .word 0x01400008  # 8006ca04
    .word 0x24090036  # 8006ca08
    .word 0x00000000  # 8006ca0c
