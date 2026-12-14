.set noreorder
.set noat

.section .text._SsVmGetSeqVol,"ax",@progbits
.balign 4

.globl _SsVmGetSeqVol
_SsVmGetSeqVol:
    .word 0x308200ff  # 80080164
    .word 0x00021080  # 80080168
    .word 0x3c018017  # 8008016c
    .word 0x00220821  # 80080170
    .word 0x8c2318a8  # 80080174
    .word 0x3c078010  # 80080178
    .word 0x24e71a6e  # 8008017c
    .word 0xa4e40000  # 80080180
    .word 0x3084ff00  # 80080184
    .word 0x00042203  # 80080188
    .word 0x00041040  # 8008018c
    .word 0x00441021  # 80080190
    .word 0x00021080  # 80080194
    .word 0x00441023  # 80080198
    .word 0x00021100  # 8008019c
    .word 0x00621821  # 800801a0
    .word 0x94620058  # 800801a4
    .word 0x00000000  # 800801a8
    .word 0xa4a20000  # 800801ac
    .word 0x9462005a  # 800801b0
    .word 0x00000000  # 800801b4
    .word 0xa4c20000  # 800801b8
    .word 0x84e20000  # 800801bc
    .word 0x03e00008  # 800801c0
    .word 0x00000000  # 800801c4
