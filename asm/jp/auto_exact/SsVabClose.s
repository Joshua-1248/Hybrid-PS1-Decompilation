.set noreorder
.set noat

.section .text.SsVabClose,"ax",@progbits
.balign 4

.globl SsVabClose
SsVabClose:
    .word 0x27bdffe8  # 80080a3c
    .word 0x3082ffff  # 80080a40
    .word 0x2c420010  # 80080a44
    .word 0xafbf0014  # 80080a48
    .word 0x10400017  # 80080a4c
    .word 0xafb00010  # 80080a50
    .word 0x00041400  # 80080a54
    .word 0x00028403  # 80080a58
    .word 0x3c018010  # 80080a5c
    .word 0x00300821  # 80080a60
    .word 0x90231a78  # 80080a64
    .word 0x24020001  # 80080a68
    .word 0x1462000f  # 80080a6c
    .word 0x00101080  # 80080a70
    .word 0x3c018017  # 80080a74
    .word 0x00220821  # 80080a78
    .word 0x8c246410  # 80080a7c
    .word 0x0c0202b0  # 80080a80
    .word 0x00000000  # 80080a84
    .word 0x3c018010  # 80080a88
    .word 0x00300821  # 80080a8c
    .word 0xa0201a78  # 80080a90
    .word 0x3c028017  # 80080a94
    .word 0x94426408  # 80080a98
    .word 0x00000000  # 80080a9c
    .word 0x2442ffff  # 80080aa0
    .word 0x3c018017  # 80080aa4
    .word 0xa4226408  # 80080aa8
    .word 0x8fbf0014  # 80080aac
    .word 0x8fb00010  # 80080ab0
    .word 0x27bd0018  # 80080ab4
    .word 0x03e00008  # 80080ab8
    .word 0x00000000  # 80080abc
