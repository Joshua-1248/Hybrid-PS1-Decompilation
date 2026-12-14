.set noreorder
.set noat

.section .text.auto_func_800820d0,"ax",@progbits
.balign 4

.globl CdGetSector
CdGetSector:
    .word 0x27bdffe8  # 800820d0
    .word 0xafbf0010  # 800820d4
    .word 0x0c020df3  # 800820d8
    .word 0x00000000  # 800820dc
    .word 0x8fbf0010  # 800820e0
    .word 0x2c420001  # 800820e4
    .word 0x03e00008  # 800820e8
    .word 0x27bd0018  # 800820ec
