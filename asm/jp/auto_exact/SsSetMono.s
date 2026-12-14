.set noreorder
.set noat

.section .text.SsSetMono,"ax",@progbits
.balign 4

.globl SsSetMono
SsSetMono:
    .word 0x24020001  # 800809e8
    .word 0x3c01800f  # 800809ec
    .word 0xa4225428  # 800809f0
    .word 0x03e00008  # 800809f4
    .word 0x00000000  # 800809f8
