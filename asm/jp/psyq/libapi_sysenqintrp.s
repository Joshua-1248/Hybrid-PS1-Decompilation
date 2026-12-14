.set noreorder
.set noat

.section .text.libapi_sysenqintrp,"ax",@progbits
.balign 4

.globl SysEnqIntRP
SysEnqIntRP:
    .word 0x240a00c0  # 8006d294
    .word 0x01400008  # 8006d298
    .word 0x24090002  # 8006d29c
    .word 0x00000000  # 8006d2a0
