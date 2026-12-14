.set noreorder
.set noat

.section .text._cwb,"ax",@progbits
.balign 4

.globl _cwb
_cwb:
    .word 0x27bdfff8  # 80071c9c
    .word 0x24a6ffff  # 80071ca0
    .word 0x3c03800a  # 80071ca4
    .word 0x8c63c244  # 80071ca8
    .word 0x3c020400  # 80071cac
    .word 0xac620000  # 80071cb0
    .word 0x10a0000a  # 80071cb4
    .word 0x00001021  # 80071cb8
    .word 0x2405ffff  # 80071cbc
    .word 0x8c830000  # 80071cc0
    .word 0x24840004  # 80071cc4
    .word 0x3c02800a  # 80071cc8
    .word 0x8c42c240  # 80071ccc
    .word 0x24c6ffff  # 80071cd0
    .word 0xac430000  # 80071cd4
    .word 0x14c5fff9  # 80071cd8
    .word 0x00001021  # 80071cdc
    .word 0x27bd0008  # 80071ce0
    .word 0x03e00008  # 80071ce4
    .word 0x00000000  # 80071ce8
