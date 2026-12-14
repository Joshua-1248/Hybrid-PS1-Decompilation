.set noreorder
.set noat

.section .text.libapi_stoppad2,"ax",@progbits
.balign 4

.globl StopPAD2
StopPAD2:
    .word 0x240a00b0  # 8006d274
    .word 0x01400008  # 8006d278
    .word 0x24090014  # 8006d27c
    .word 0x00000000  # 8006d280
