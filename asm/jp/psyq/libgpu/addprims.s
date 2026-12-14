.set noreorder
.set noat

.section .text.addprims,"ax",@progbits
.balign 4

.globl AddPrims
AddPrims:
    .word 0x3c0700ff  # 8006f284
    .word 0x34e7ffff  # 8006f288
    .word 0x3c08ff00  # 8006f28c
    .word 0x8cc30000  # 8006f290
    .word 0x8c820000  # 8006f294
    .word 0x00681824  # 8006f298
    .word 0x00471024  # 8006f29c
    .word 0x00621825  # 8006f2a0
    .word 0xacc30000  # 8006f2a4
    .word 0x8c820000  # 8006f2a8
    .word 0x00a72824  # 8006f2ac
    .word 0x00481024  # 8006f2b0
    .word 0x00451025  # 8006f2b4
    .word 0x03e00008  # 8006f2b8
    .word 0xac820000  # 8006f2bc
