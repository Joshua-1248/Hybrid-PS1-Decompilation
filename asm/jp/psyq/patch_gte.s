.set noreorder
.set noat

.section .text.patch_gte,"ax",@progbits
.balign 4

.globl _patch_gte
_patch_gte:
    .word 0x00000000  # 8006edc8
    .word 0x3c01800a  # 8006edcc
    .word 0xac3fe704  # 8006edd0
    .word 0x0c01b264  # 8006edd4
    .word 0x00000000  # 8006edd8
    .word 0x240a00b0  # 8006eddc
    .word 0x0140f809  # 8006ede0
    .word 0x24090056  # 8006ede4
    .word 0x3c0a8007  # 8006ede8
    .word 0x3c098007  # 8006edec
    .word 0x8c420018  # 8006edf0
    .word 0x254aee34  # 8006edf4
    .word 0x2529ee6c  # 8006edf8
    .word 0x8d430000  # 8006edfc
    .word 0x254a0004  # 8006ee00
    .word 0x24420004  # 8006ee04
    .word 0x1549fffc  # 8006ee08
    .word 0xac43fffc  # 8006ee0c
    .word 0x0c01b4d1  # 8006ee10
    .word 0x00000000  # 8006ee14
    .word 0x0c01b268  # 8006ee18
    .word 0x00000000  # 8006ee1c
    .word 0x3c1f800a  # 8006ee20
    .word 0x8fffe704  # 8006ee24
    .word 0x00000000  # 8006ee28
    .word 0x03e00008  # 8006ee2c
    .word 0x00000000  # 8006ee30
