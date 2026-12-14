.set noreorder
.set noat

.section .text.setdrawmode,"ax",@progbits
.balign 4

.globl SetDrawMode
SetDrawMode:
    .word 0x27bdffe0  # 80070bdc
    .word 0xafb00010  # 80070be0
    .word 0x00808021  # 80070be4
    .word 0x00a02021  # 80070be8
    .word 0x24020002  # 80070bec
    .word 0x00c02821  # 80070bf0
    .word 0xafb10014  # 80070bf4
    .word 0x8fb10030  # 80070bf8
    .word 0x30e6ffff  # 80070bfc
    .word 0xafbf0018  # 80070c00
    .word 0x0c01c437  # 80070c04
    .word 0xa2020003  # 80070c08
    .word 0xae020004  # 80070c0c
    .word 0x0c01c4c4  # 80070c10
    .word 0x02202021  # 80070c14
    .word 0xae020008  # 80070c18
    .word 0x8fbf0018  # 80070c1c
    .word 0x8fb10014  # 80070c20
    .word 0x8fb00010  # 80070c24
    .word 0x27bd0020  # 80070c28
    .word 0x03e00008  # 80070c2c
    .word 0x00000000  # 80070c30
