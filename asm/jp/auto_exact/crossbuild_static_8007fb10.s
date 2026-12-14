.set noreorder
.set noat

.section .text._SsVmGetProgVol,"ax",@progbits
.balign 4

.globl _SsVmGetProgVol
_SsVmGetProgVol:
    .word 0x27bdffe8  # 8007fb10
    .word 0x00042400  # 8007fb14
    .word 0x00052c00  # 8007fb18
    .word 0xafb00010  # 8007fb1c
    .word 0x00058403  # 8007fb20
    .word 0x00042403  # 8007fb24
    .word 0xafbf0014  # 8007fb28
    .word 0x0c020249  # 8007fb2c
    .word 0x02002821  # 8007fb30
    .word 0x14400006  # 8007fb34
    .word 0x2402ffff  # 8007fb38
    .word 0x3c03800f  # 8007fb3c
    .word 0x8c637db4  # 8007fb40
    .word 0x00101100  # 8007fb44
    .word 0x00431021  # 8007fb48
    .word 0x90420001  # 8007fb4c
    .word 0x8fbf0014  # 8007fb50
    .word 0x8fb00010  # 8007fb54
    .word 0x27bd0018  # 8007fb58
    .word 0x03e00008  # 8007fb5c
    .word 0x00000000  # 8007fb60
