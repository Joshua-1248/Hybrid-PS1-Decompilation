.set noreorder
.set noat

.section .text.libapi_sysdeqintrp,"ax",@progbits
.balign 4

.globl SysDeqIntRP
SysDeqIntRP:
    .word 0x240a00c0  # 8006d2a4
    .word 0x01400008  # 8006d2a8
    .word 0x24090003  # 8006d2ac
    .word 0x00000000  # 8006d2b0
