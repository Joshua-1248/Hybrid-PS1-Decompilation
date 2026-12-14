.set noreorder
.set noat

.section .text.libapi_getconf,"ax",@progbits
.balign 4

.globl GetConf
GetConf:
    .word 0x240a00a0  # 8006c920
    .word 0x01400008  # 8006c924
    .word 0x2409009d  # 8006c928
    .word 0x00000000  # 8006c92c
