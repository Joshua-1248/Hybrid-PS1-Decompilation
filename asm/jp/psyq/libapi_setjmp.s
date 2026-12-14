.set noreorder
.set noat

.section .text.libapi_setjmp,"ax",@progbits
.balign 4

.globl setjmp
setjmp:
    .word 0x240a00a0  # 80084cf8
    .word 0x01400008  # 80084cfc
    .word 0x24090013  # 80084d00
    .word 0x00000000  # 80084d04
