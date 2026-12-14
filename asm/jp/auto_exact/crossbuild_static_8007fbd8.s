.set noreorder
.set noat

.section .text._SsVmGetProgPan,"ax",@progbits
.balign 4

.globl _SsVmGetProgPan
_SsVmGetProgPan:
    .word 0x27bdffe8  # 8007fbd8
    .word 0x00042400  # 8007fbdc
    .word 0x00052c00  # 8007fbe0
    .word 0xafb00010  # 8007fbe4
    .word 0x00058403  # 8007fbe8
    .word 0x00042403  # 8007fbec
    .word 0xafbf0014  # 8007fbf0
    .word 0x0c020249  # 8007fbf4
    .word 0x02002821  # 8007fbf8
    .word 0x14400006  # 8007fbfc
    .word 0x2402ffff  # 8007fc00
    .word 0x3c03800f  # 8007fc04
    .word 0x8c637db4  # 8007fc08
    .word 0x00101100  # 8007fc0c
    .word 0x00431021  # 8007fc10
    .word 0x90420004  # 8007fc14
    .word 0x8fbf0014  # 8007fc18
    .word 0x8fb00010  # 8007fc1c
    .word 0x27bd0018  # 8007fc20
    .word 0x03e00008  # 8007fc24
    .word 0x00000000  # 8007fc28
