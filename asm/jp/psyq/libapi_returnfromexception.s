.set noreorder
.set noat

.section .text.libapi_returnfromexception,"ax",@progbits
.balign 4

.globl ReturnFromException
ReturnFromException:
    .word 0x240a00b0  # 8006de20
    .word 0x01400008  # 8006de24
    .word 0x24090017  # 8006de28
    .word 0x00000000  # 8006de2c
