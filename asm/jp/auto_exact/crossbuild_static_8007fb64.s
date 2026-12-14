.set noreorder
.set noat

.section .text._SsVmSetProgPan,"ax",@progbits
.balign 4

.globl _SsVmSetProgPan
_SsVmSetProgPan:
    .word 0x27bdffe0  # 8007fb64
    .word 0xafb10014  # 8007fb68
    .word 0x00c08821  # 8007fb6c
    .word 0x00042400  # 8007fb70
    .word 0x00052c00  # 8007fb74
    .word 0xafb00010  # 8007fb78
    .word 0x00058403  # 8007fb7c
    .word 0x00042403  # 8007fb80
    .word 0xafbf0018  # 8007fb84
    .word 0x0c020249  # 8007fb88
    .word 0x02002821  # 8007fb8c
    .word 0x1440000b  # 8007fb90
    .word 0x2402ffff  # 8007fb94
    .word 0x3c02800f  # 8007fb98
    .word 0x8c427db4  # 8007fb9c
    .word 0x00101900  # 8007fba0
    .word 0x00621021  # 8007fba4
    .word 0xa0510004  # 8007fba8
    .word 0x3c02800f  # 8007fbac
    .word 0x8c427db4  # 8007fbb0
    .word 0x00000000  # 8007fbb4
    .word 0x00621821  # 8007fbb8
    .word 0x90620004  # 8007fbbc
    .word 0x8fbf0018  # 8007fbc0
    .word 0x8fb10014  # 8007fbc4
    .word 0x8fb00010  # 8007fbc8
    .word 0x27bd0020  # 8007fbcc
    .word 0x03e00008  # 8007fbd0
    .word 0x00000000  # 8007fbd4
