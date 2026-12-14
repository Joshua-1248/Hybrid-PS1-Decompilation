.set noreorder
.set noat

.section .text.libapi_stopcard2,"ax",@progbits
.balign 4

.globl StopCARD2
StopCARD2:
    .word 0x240a00b0  # 800857e0
    .word 0x01400008  # 800857e4
    .word 0x2409004c  # 800857e8
    .word 0x00000000  # 800857ec
