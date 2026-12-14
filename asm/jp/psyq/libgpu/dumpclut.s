.set noreorder
.set noat

.section .text.dumpclut,"ax",@progbits
.balign 4

.globl DumpClut
DumpClut:
    .word 0x27bdffe8  # 8006f1d0
    .word 0x00803021  # 8006f1d4
    .word 0x30c5003f  # 8006f1d8
    .word 0x30c6ffff  # 8006f1dc
    .word 0x3c048001  # 8006f1e0
    .word 0x24845aa4  # 8006f1e4
    .word 0x00052900  # 8006f1e8
    .word 0x3c02800a  # 8006f1ec
    .word 0x8c42c16c  # 8006f1f0
    .word 0xafbf0010  # 8006f1f4
    .word 0x0040f809  # 8006f1f8
    .word 0x00063182  # 8006f1fc
    .word 0x8fbf0010  # 8006f200
    .word 0x27bd0018  # 8006f204
    .word 0x03e00008  # 8006f208
    .word 0x00000000  # 8006f20c
