.set noreorder
.set noat

.section .text.SpuSetTransferStartAddr,"ax",@progbits
.balign 4

.globl SpuSetTransferStartAddr
SpuSetTransferStartAddr:
    .word 0x27bdffe8  # 80081698
    .word 0x00802821  # 8008169c
    .word 0x3c020007  # 800816a0
    .word 0x3442efe8  # 800816a4
    .word 0x24a3eff0  # 800816a8
    .word 0x0043102b  # 800816ac
    .word 0x1440000a  # 800816b0
    .word 0xafbf0010  # 800816b4
    .word 0x0c01d2f0  # 800816b8
    .word 0x2404ffff  # 800816bc
    .word 0x3c03800a  # 800816c0
    .word 0x8c63c2b8  # 800816c4
    .word 0x3c01800a  # 800816c8
    .word 0xa422c2a8  # 800816cc
    .word 0x3042ffff  # 800816d0
    .word 0x080205b8  # 800816d4
    .word 0x00621004  # 800816d8
    .word 0x00001021  # 800816dc
    .word 0x8fbf0010  # 800816e0
    .word 0x27bd0018  # 800816e4
    .word 0x03e00008  # 800816e8
    .word 0x00000000  # 800816ec
