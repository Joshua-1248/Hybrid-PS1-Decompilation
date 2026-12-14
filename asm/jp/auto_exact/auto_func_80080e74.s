.set noreorder
.set noat

.section .text.SsVabOpenHeadSticky,"ax",@progbits
.balign 4

.globl SsVabOpenHeadSticky
SsVabOpenHeadSticky:
    .word 0x27bdffe8  # 80080e74
    .word 0xafbf0010  # 80080e78
    .word 0x00c03821  # 80080e7c
    .word 0x00052c00  # 80080e80
    .word 0x00052c03  # 80080e84
    .word 0x0c0203b5  # 80080e88
    .word 0x24060001  # 80080e8c
    .word 0x00021400  # 80080e90
    .word 0x8fbf0010  # 80080e94
    .word 0x00021403  # 80080e98
    .word 0x03e00008  # 80080e9c
    .word 0x27bd0018  # 80080ea0
