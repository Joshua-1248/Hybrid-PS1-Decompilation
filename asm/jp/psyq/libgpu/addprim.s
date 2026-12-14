.set noreorder
.set noat

.section .text.addprim,"ax",@progbits
.balign 4

.globl AddPrim
AddPrim:
    .word 0x3c0600ff  # 8006f248
    .word 0x34c6ffff  # 8006f24c
    .word 0x3c07ff00  # 8006f250
    .word 0x8ca30000  # 8006f254
    .word 0x8c820000  # 8006f258
    .word 0x00671824  # 8006f25c
    .word 0x00461024  # 8006f260
    .word 0x00621825  # 8006f264
    .word 0xaca30000  # 8006f268
    .word 0x8c820000  # 8006f26c
    .word 0x00a62824  # 8006f270
    .word 0x00471024  # 8006f274
    .word 0x00451025  # 8006f278
    .word 0x03e00008  # 8006f27c
    .word 0xac820000  # 8006f280
