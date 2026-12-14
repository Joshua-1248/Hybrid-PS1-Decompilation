.set noreorder
.set noat

.section .text.dumptpage,"ax",@progbits
.balign 4

.globl DumpTPage
DumpTPage:
    .word 0x27bdffe0  # 8006f170
    .word 0x3087ffff  # 8006f174
    .word 0x00071900  # 8006f178
    .word 0x30630100  # 8006f17c
    .word 0x00071082  # 8006f180
    .word 0x30420200  # 8006f184
    .word 0x00621821  # 8006f188
    .word 0x000729c2  # 8006f18c
    .word 0x00073142  # 8006f190
    .word 0x00073980  # 8006f194
    .word 0x3c048001  # 8006f198
    .word 0x24845a8c  # 8006f19c
    .word 0x30a50003  # 8006f1a0
    .word 0x30c60003  # 8006f1a4
    .word 0x3c02800a  # 8006f1a8
    .word 0x8c42c16c  # 8006f1ac
    .word 0x30e707c0  # 8006f1b0
    .word 0xafbf0018  # 8006f1b4
    .word 0x0040f809  # 8006f1b8
    .word 0xafa30010  # 8006f1bc
    .word 0x8fbf0018  # 8006f1c0
    .word 0x27bd0020  # 8006f1c4
    .word 0x03e00008  # 8006f1c8
    .word 0x00000000  # 8006f1cc
