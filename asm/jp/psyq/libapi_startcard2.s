.set noreorder
.set noat

.section .text.libapi_startcard2,"ax",@progbits
.balign 4

.globl StartCARD2
StartCARD2:
    .word 0x240a00b0  # 800857d0
    .word 0x01400008  # 800857d4
    .word 0x2409004b  # 800857d8
    .word 0x00000000  # 800857dc
