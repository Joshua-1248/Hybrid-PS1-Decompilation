.set noreorder
.set noat

.section .text.auto_leaf_80081cf0,"ax",@progbits
.balign 4

.globl CdReadyCallback
CdReadyCallback:
    .word 0x3c02800a  # 80081cf0
    .word 0x8c42ccf0  # 80081cf4
    .word 0x3c01800a  # 80081cf8
    .word 0xac24ccf0  # 80081cfc
    .word 0x03e00008  # 80081d00
    .word 0x00000000  # 80081d04
