.set noreorder
.set noat

.section .text._SsVmGetSeqLVol,"ax",@progbits
.balign 4

.globl _SsVmGetSeqLVol
_SsVmGetSeqLVol:
    .word 0x308200ff  # 800801c8
    .word 0x00021080  # 800801cc
    .word 0x3c018017  # 800801d0
    .word 0x00220821  # 800801d4
    .word 0x8c2318a8  # 800801d8
    .word 0x3c018010  # 800801dc
    .word 0xa4241a6e  # 800801e0
    .word 0x3084ff00  # 800801e4
    .word 0x00042203  # 800801e8
    .word 0x00041040  # 800801ec
    .word 0x00441021  # 800801f0
    .word 0x00021080  # 800801f4
    .word 0x00441023  # 800801f8
    .word 0x00021100  # 800801fc
    .word 0x00621821  # 80080200
    .word 0x84620058  # 80080204
    .word 0x03e00008  # 80080208
    .word 0x00000000  # 8008020c
