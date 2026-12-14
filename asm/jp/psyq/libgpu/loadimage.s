.set noreorder
.set noat

.section .text.loadimage,"ax",@progbits
.balign 4

.globl LoadImage
LoadImage:
    .word 0x27bdffe0  # 8006ff94
    .word 0xafb00010  # 8006ff98
    .word 0x00808021  # 8006ff9c
    .word 0xafb10014  # 8006ffa0
    .word 0x00a08821  # 8006ffa4
    .word 0x3c048001  # 8006ffa8
    .word 0x24845c90  # 8006ffac
    .word 0xafbf0018  # 8006ffb0
    .word 0x0c01bf4f  # 8006ffb4
    .word 0x02002821  # 8006ffb8
    .word 0x02002821  # 8006ffbc
    .word 0x3c02800a  # 8006ffc0
    .word 0x8c42c168  # 8006ffc4
    .word 0x24060008  # 8006ffc8
    .word 0x8c440020  # 8006ffcc
    .word 0x8c420008  # 8006ffd0
    .word 0x00000000  # 8006ffd4
    .word 0x0040f809  # 8006ffd8
    .word 0x02203821  # 8006ffdc
    .word 0x8fbf0018  # 8006ffe0
    .word 0x8fb10014  # 8006ffe4
    .word 0x8fb00010  # 8006ffe8
    .word 0x27bd0020  # 8006ffec
    .word 0x03e00008  # 8006fff0
    .word 0x00000000  # 8006fff4
