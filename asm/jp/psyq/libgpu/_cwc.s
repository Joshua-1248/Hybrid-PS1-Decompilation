.set noreorder
.set noat

.section .text._cwc,"ax",@progbits
.balign 4

.globl _cwc
_cwc:
    .word 0x3c030400  # 80071cec
    .word 0x3c02800a  # 80071cf0
    .word 0x8c42c244  # 80071cf4
    .word 0x34630002  # 80071cf8
    .word 0xac430000  # 80071cfc
    .word 0x3c02800a  # 80071d00
    .word 0x8c42c248  # 80071d04
    .word 0x00000000  # 80071d08
    .word 0xac440000  # 80071d0c
    .word 0x3c02800a  # 80071d10
    .word 0x8c42c24c  # 80071d14
    .word 0x3c030100  # 80071d18
    .word 0xac400000  # 80071d1c
    .word 0x3c02800a  # 80071d20
    .word 0x8c42c250  # 80071d24
    .word 0x34630401  # 80071d28
    .word 0xac430000  # 80071d2c
    .word 0x03e00008  # 80071d30
    .word 0x00000000  # 80071d34
