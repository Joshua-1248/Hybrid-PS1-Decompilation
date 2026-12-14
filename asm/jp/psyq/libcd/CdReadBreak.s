.set noreorder
.set noat

.section .text.CdReadBreak,"ax",@progbits
.balign 4

.globl CdReadBreak
CdReadBreak:
    .word 0x27bdffe8  # 80084a1c
    .word 0xafb00010  # 80084a20
    .word 0x3c10800a  # 80084a24
    .word 0x2610d038  # 80084a28
    .word 0xafbf0014  # 80084a2c
    .word 0x8e020000  # 80084a30
    .word 0x00000000  # 80084a34
    .word 0x30420001  # 80084a38
    .word 0x10400003  # 80084a3c
    .word 0x00000000  # 80084a40
    .word 0x0c02084d  # 80084a44
    .word 0x00002021  # 80084a48
    .word 0x3c01800a  # 80084a4c
    .word 0xac20d01c  # 80084a50
    .word 0x3c04800a  # 80084a54
    .word 0x8c84d02c  # 80084a58
    .word 0x0c020736  # 80084a5c
    .word 0x00000000  # 80084a60
    .word 0x3c04800a  # 80084a64
    .word 0x8c84d030  # 80084a68
    .word 0x0c02073c  # 80084a6c
    .word 0x00000000  # 80084a70
    .word 0x8e020000  # 80084a74
    .word 0x00000000  # 80084a78
    .word 0x30420001  # 80084a7c
    .word 0x10400006  # 80084a80
    .word 0x24040009  # 80084a84
    .word 0x3c04800a  # 80084a88
    .word 0x8c84d034  # 80084a8c
    .word 0x0c020844  # 80084a90
    .word 0x00000000  # 80084a94
    .word 0x24040009  # 80084a98
    .word 0x0c020790  # 80084a9c
    .word 0x00002821  # 80084aa0
    .word 0x8fbf0014  # 80084aa4
    .word 0x8fb00010  # 80084aa8
    .word 0x27bd0018  # 80084aac
    .word 0x03e00008  # 80084ab0
    .word 0x00000000  # 80084ab4
