.set noreorder
.set noat

.section .text.setdrawmove,"ax",@progbits
.balign 4

.globl SetDrawMove
SetDrawMove:
    .word 0x00804021  # 8006f54c
    .word 0x84a20004  # 8006f550
    .word 0x00000000  # 8006f554
    .word 0x10400005  # 8006f558
    .word 0x24040005  # 8006f55c
    .word 0x84a20006  # 8006f560
    .word 0x00000000  # 8006f564
    .word 0x14400003  # 8006f568
    .word 0x3c020100  # 8006f56c
    .word 0x00002021  # 8006f570
    .word 0x3c020100  # 8006f574
    .word 0xad020004  # 8006f578
    .word 0x3c028000  # 8006f57c
    .word 0xad020008  # 8006f580
    .word 0x00071400  # 8006f584
    .word 0x30c3ffff  # 8006f588
    .word 0xa1040003  # 8006f58c
    .word 0x8ca40000  # 8006f590
    .word 0x00431025  # 8006f594
    .word 0xad020010  # 8006f598
    .word 0xad04000c  # 8006f59c
    .word 0x8ca20004  # 8006f5a0
    .word 0x03e00008  # 8006f5a4
    .word 0xad020014  # 8006f5a8
