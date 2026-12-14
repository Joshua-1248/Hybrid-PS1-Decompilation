.set noreorder
.set noat

.section .text.crossbuild_static_80081b24,"ax",@progbits
.balign 4

.globl CD_cbread
CD_cbread:
    .word 0x27bdffe8  # 80081b24
    .word 0xafbf0010  # 80081b28
    .word 0x3c04f000  # 80081b2c
    .word 0x34840003  # 80081b30
    .word 0x0c01d370  # 80081b34
    .word 0x24050040  # 80081b38
    .word 0x8fbf0010  # 80081b3c
    .word 0x27bd0018  # 80081b40
    .word 0x03e00008  # 80081b44
    .word 0x00000000  # 80081b48
