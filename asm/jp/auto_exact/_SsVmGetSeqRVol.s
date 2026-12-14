.set noreorder
.set noat

.section .text._SsVmGetSeqRVol,"ax",@progbits
.balign 4

.globl _SsVmGetSeqRVol
_SsVmGetSeqRVol:
    .word 0x308200ff  # 80080210
    .word 0x00021080  # 80080214
    .word 0x3c018017  # 80080218
    .word 0x00220821  # 8008021c
    .word 0x8c2318a8  # 80080220
    .word 0x3c018010  # 80080224
    .word 0xa4241a6e  # 80080228
    .word 0x3084ff00  # 8008022c
    .word 0x00042203  # 80080230
    .word 0x00041040  # 80080234
    .word 0x00441021  # 80080238
    .word 0x00021080  # 8008023c
    .word 0x00441023  # 80080240
    .word 0x00021100  # 80080244
    .word 0x00621821  # 80080248
    .word 0x8462005a  # 8008024c
    .word 0x03e00008  # 80080250
    .word 0x00000000  # 80080254
