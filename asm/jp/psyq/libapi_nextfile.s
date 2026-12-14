.set noreorder
.set noat

.section .text.libapi_nextfile,"ax",@progbits
.balign 4

.globl nextfile
nextfile:
    .word 0x240a00b0  # 8006ca30
    .word 0x01400008  # 8006ca34
    .word 0x24090043  # 8006ca38
    .word 0x00000000  # 8006ca3c
