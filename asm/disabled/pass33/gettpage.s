.set noreorder
.set noat

.section .text.gettpage,"ax",@progbits
.balign 4

.globl GetTPage
GetTPage:
    .word 0x30820003  # 8006f11c
    .word 0x000211c0  # 8006f120
    .word 0x30a50003  # 8006f124
    .word 0x00052940  # 8006f128
    .word 0x00451025  # 8006f12c
    .word 0x30e30100  # 8006f130
    .word 0x00031903  # 8006f134
    .word 0x00431025  # 8006f138
    .word 0x30c603ff  # 8006f13c
    .word 0x00063183  # 8006f140
    .word 0x00461025  # 8006f144
    .word 0x30e70200  # 8006f148
    .word 0x00073880  # 8006f14c
    .word 0x03e00008  # 8006f150
    .word 0x00471025  # 8006f154
