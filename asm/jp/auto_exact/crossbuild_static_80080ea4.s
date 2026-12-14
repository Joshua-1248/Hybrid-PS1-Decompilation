.set noreorder
.set noat

.section .text.SsVabFakeHead,"ax",@progbits
.balign 4

.globl SsVabFakeHead
SsVabFakeHead:
    .word 0x27bdffe8  # 80080ea4
    .word 0xafbf0010  # 80080ea8
    .word 0x00c03821  # 80080eac
    .word 0x00052c00  # 80080eb0
    .word 0x00052c03  # 80080eb4
    .word 0x0c0203b5  # 80080eb8
    .word 0x24060001  # 80080ebc
    .word 0x00021400  # 80080ec0
    .word 0x8fbf0010  # 80080ec4
    .word 0x00021403  # 80080ec8
    .word 0x03e00008  # 80080ecc
    .word 0x27bd0018  # 80080ed0
