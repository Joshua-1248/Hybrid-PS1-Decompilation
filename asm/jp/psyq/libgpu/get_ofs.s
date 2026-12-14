.set noreorder
.set noat

.section .text.get_ofs,"ax",@progbits
.balign 4

.globl get_ofs
get_ofs:
    .word 0x3c02800a  # 800712cc
    .word 0x9042c170  # 800712d0
    .word 0x00000000  # 800712d4
    .word 0x2442ffff  # 800712d8
    .word 0x2c420002  # 800712dc
    .word 0x14400005  # 800712e0
    .word 0x30a30fff  # 800712e4
    .word 0x30a307ff  # 800712e8
    .word 0x00031ac0  # 800712ec
    .word 0x0801c4c0  # 800712f0
    .word 0x308207ff  # 800712f4
    .word 0x00031b00  # 800712f8
    .word 0x30820fff  # 800712fc
    .word 0x3c04e500  # 80071300
    .word 0x00441025  # 80071304
    .word 0x03e00008  # 80071308
    .word 0x00621025  # 8007130c
