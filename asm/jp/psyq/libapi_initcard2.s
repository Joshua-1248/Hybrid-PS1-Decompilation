.set noreorder
.set noat

.section .text.libapi_initcard2,"ax",@progbits
.balign 4

.globl InitCARD2
InitCARD2:
    .word 0x240a00b0  # 800857c0
    .word 0x01400008  # 800857c4
    .word 0x2409004a  # 800857c8
    .word 0x00000000  # 800857cc
