.set noreorder
.set noat

.section .text.Pad1,"ax",@progbits
.balign 4

.globl _Pad1
_Pad1:
    .word 0x3c028009  # 8006d1ac
    .word 0x8c426c98  # 8006d1b0
    .word 0x27bdfff0  # 8006d1b4
    .word 0xa440000a  # 8006d1b8
    .word 0x2402000a  # 8006d1bc
    .word 0xafa20000  # 8006d1c0
    .word 0x8fa20000  # 8006d1c4
    .word 0x00000000  # 8006d1c8
    .word 0x2442ffff  # 8006d1cc
    .word 0xafa20000  # 8006d1d0
    .word 0x8fa30000  # 8006d1d4
    .word 0x2402ffff  # 8006d1d8
    .word 0x1062000a  # 8006d1dc
    .word 0x00001021  # 8006d1e0
    .word 0x2403ffff  # 8006d1e4
    .word 0x8fa20000  # 8006d1e8
    .word 0x00000000  # 8006d1ec
    .word 0x2442ffff  # 8006d1f0
    .word 0xafa20000  # 8006d1f4
    .word 0x8fa20000  # 8006d1f8
    .word 0x00000000  # 8006d1fc
    .word 0x1443fff9  # 8006d200
    .word 0x00001021  # 8006d204
    .word 0x27bd0010  # 8006d208
    .word 0x03e00008  # 8006d20c
    .word 0x00000000  # 8006d210
