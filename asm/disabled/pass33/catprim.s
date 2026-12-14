.set noreorder
.set noat

.section .text.catprim,"ax",@progbits
.balign 4

.globl CatPrim
CatPrim:
    .word 0x3c0600ff  # 8006f2c0
    .word 0x34c6ffff  # 8006f2c4
    .word 0x3c03ff00  # 8006f2c8
    .word 0x8c820000  # 8006f2cc
    .word 0x00a62824  # 8006f2d0
    .word 0x00431024  # 8006f2d4
    .word 0x00451025  # 8006f2d8
    .word 0x03e00008  # 8006f2dc
    .word 0xac820000  # 8006f2e0
