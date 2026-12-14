.set noreorder
.set noat

.section .text.xbuild_80082110,"ax",@progbits
.balign 4

.globl CdDataCallback
CdDataCallback:
    .word 0x27bdffe8  # 80082110
    .word 0xafbf0010  # 80082114
    .word 0x00802821  # 80082118
    .word 0x0c01b5dc  # 8008211c
    .word 0x24040003  # 80082120
    .word 0x8fbf0010  # 80082124
    .word 0x27bd0018  # 80082128
    .word 0x03e00008  # 8008212c
    .word 0x00000000  # 80082130
