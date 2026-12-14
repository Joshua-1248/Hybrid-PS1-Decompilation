.set noreorder
.set noat

.section .text.setdefdispenv,"ax",@progbits
.balign 4

.globl SetDefDispEnv
SetDefDispEnv:
    .word 0x8fa30010  # 8006f0e0
    .word 0x00801021  # 8006f0e4
    .word 0xa4450000  # 8006f0e8
    .word 0xa4460002  # 8006f0ec
    .word 0xa4470004  # 8006f0f0
    .word 0xa4400008  # 8006f0f4
    .word 0xa440000a  # 8006f0f8
    .word 0xa440000c  # 8006f0fc
    .word 0xa440000e  # 8006f100
    .word 0xa0400011  # 8006f104
    .word 0xa0400010  # 8006f108
    .word 0xa0400013  # 8006f10c
    .word 0xa0400012  # 8006f110
    .word 0x03e00008  # 8006f114
    .word 0xa4430006  # 8006f118
