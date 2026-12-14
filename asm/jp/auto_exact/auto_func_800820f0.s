.set noreorder
.set noat

.section .text.auto_func_800820f0,"ax",@progbits
.balign 4

.globl CdGetSector2
CdGetSector2:
    .word 0x27bdffe8  # 800820f0
    .word 0xafbf0010  # 800820f4
    .word 0x0c020e33  # 800820f8
    .word 0x00000000  # 800820fc
    .word 0x8fbf0010  # 80082100
    .word 0x2c420001  # 80082104
    .word 0x03e00008  # 80082108
    .word 0x27bd0018  # 8008210c
