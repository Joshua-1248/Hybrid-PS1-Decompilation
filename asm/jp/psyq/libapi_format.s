.set noreorder
.set noat

.section .text.libapi_format,"ax",@progbits
.balign 4

.globl format
format:
    .word 0x240a00b0  # 8006ca10
    .word 0x01400008  # 8006ca14
    .word 0x24090041  # 8006ca18
    .word 0x00000000  # 8006ca1c
