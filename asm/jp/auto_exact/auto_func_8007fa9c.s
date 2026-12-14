.set noreorder
.set noat

.section .text._SsVmSetProgVol,"ax",@progbits
.balign 4

.globl _SsVmSetProgVol
_SsVmSetProgVol:
    .word 0x27bdffe0  # 8007fa9c
    .word 0xafb10014  # 8007faa0
    .word 0x00c08821  # 8007faa4
    .word 0x00042400  # 8007faa8
    .word 0x00052c00  # 8007faac
    .word 0xafb00010  # 8007fab0
    .word 0x00058403  # 8007fab4
    .word 0x00042403  # 8007fab8
    .word 0xafbf0018  # 8007fabc
    .word 0x0c020249  # 8007fac0
    .word 0x02002821  # 8007fac4
    .word 0x1440000b  # 8007fac8
    .word 0x2402ffff  # 8007facc
    .word 0x3c02800f  # 8007fad0
    .word 0x8c427db4  # 8007fad4
    .word 0x00101900  # 8007fad8
    .word 0x00621021  # 8007fadc
    .word 0xa0510001  # 8007fae0
    .word 0x3c02800f  # 8007fae4
    .word 0x8c427db4  # 8007fae8
    .word 0x00000000  # 8007faec
    .word 0x00621821  # 8007faf0
    .word 0x90620001  # 8007faf4
    .word 0x8fbf0018  # 8007faf8
    .word 0x8fb10014  # 8007fafc
    .word 0x8fb00010  # 8007fb00
    .word 0x27bd0020  # 8007fb04
    .word 0x03e00008  # 8007fb08
    .word 0x00000000  # 8007fb0c
