.set noreorder
.set noat

.section .text.libapi_strtoul,"ax",@progbits
.balign 4

.globl strtoul
strtoul:
    .word 0x240a00a0  # 80084ce8
    .word 0x01400008  # 80084cec
    .word 0x2409000c  # 80084cf0
    .word 0x00000000  # 80084cf4
