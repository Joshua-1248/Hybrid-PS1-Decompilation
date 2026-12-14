.set noreorder
.set noat

.section .text.setgraphdebug,"ax",@progbits
.balign 4

.globl SetGraphDebug
SetGraphDebug:
    .word 0x27bdffe8  # 8006faa8
    .word 0x3c02800a  # 8006faac
    .word 0x2442c172  # 8006fab0
    .word 0xafbf0014  # 8006fab4
    .word 0xafb00010  # 8006fab8
    .word 0x90500000  # 8006fabc
    .word 0x308500ff  # 8006fac0
    .word 0x10a0000b  # 8006fac4
    .word 0xa0440000  # 8006fac8
    .word 0x3c02800a  # 8006facc
    .word 0x8c42c16c  # 8006fad0
    .word 0x3c06800a  # 8006fad4
    .word 0x90c6c170  # 8006fad8
    .word 0x3c07800a  # 8006fadc
    .word 0x90e7c173  # 8006fae0
    .word 0x3c048001  # 8006fae4
    .word 0x24845bdc  # 8006fae8
    .word 0x0040f809  # 8006faec
    .word 0x00000000  # 8006faf0
    .word 0x02001021  # 8006faf4
    .word 0x8fbf0014  # 8006faf8
    .word 0x8fb00010  # 8006fafc
    .word 0x27bd0018  # 8006fb00
    .word 0x03e00008  # 8006fb04
    .word 0x00000000  # 8006fb08
