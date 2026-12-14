.set noreorder
.set noat

.section .text.libapi_changeclearpad,"ax",@progbits
.balign 4

.globl ChangeClearPAD
ChangeClearPAD:
    .word 0x240a00b0  # 8006ca60
    .word 0x01400008  # 8006ca64
    .word 0x2409005b  # 8006ca68
    .word 0x00000000  # 8006ca6c
