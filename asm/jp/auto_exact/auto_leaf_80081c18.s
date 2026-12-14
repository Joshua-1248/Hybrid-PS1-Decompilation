.set noreorder
.set noat

.section .text.auto_leaf_80081c18,"ax",@progbits
.balign 4

.globl CdSetDebug
CdSetDebug:
    .word 0x3c02800a  # 80081c18
    .word 0x8c42ccf8  # 80081c1c
    .word 0x3c01800a  # 80081c20
    .word 0xac24ccf8  # 80081c24
    .word 0x03e00008  # 80081c28
    .word 0x00000000  # 80081c2c
