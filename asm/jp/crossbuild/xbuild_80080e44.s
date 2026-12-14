.set noreorder
.set noat

.section .text.xbuild_80080e44,"ax",@progbits
.balign 4

.globl SsVabOpenHead
SsVabOpenHead:
    .word 0x27bdffe8  # 80080e44
    .word 0xafbf0010  # 80080e48
    .word 0x00052c00  # 80080e4c
    .word 0x00052c03  # 80080e50
    .word 0x00003021  # 80080e54
    .word 0x0c0203b5  # 80080e58
    .word 0x00003821  # 80080e5c
    .word 0x00021400  # 80080e60
    .word 0x8fbf0010  # 80080e64
    .word 0x00021403  # 80080e68
    .word 0x03e00008  # 80080e6c
    .word 0x27bd0018  # 80080e70
