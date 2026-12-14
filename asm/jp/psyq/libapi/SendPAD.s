.set noreorder
.set noat

.section .text.SendPAD,"ax",@progbits
.balign 4

.globl _SendPAD
_SendPAD:
    .word 0x3c09800a  # 8006d354
    .word 0x8d29e6e8  # 8006d358
    .word 0x27bdffe8  # 8006d35c
    .word 0xafbf0014  # 8006d360
    .word 0x0120f809  # 8006d364
    .word 0x00000000  # 8006d368
    .word 0x8fbf0014  # 8006d36c
    .word 0x27bd0018  # 8006d370
    .word 0x03e00008  # 8006d374
    .word 0x00000000  # 8006d378
