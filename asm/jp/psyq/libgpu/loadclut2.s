.set noreorder
.set noat

.section .text.loadclut2,"ax",@progbits
.balign 4

.globl LoadClut2
LoadClut2:
    .word 0x27bdffd8  # 8006efc0
    .word 0x00801021  # 8006efc4
    .word 0xafb00018  # 8006efc8
    .word 0x00a08021  # 8006efcc
    .word 0xafb1001c  # 8006efd0
    .word 0x00c08821  # 8006efd4
    .word 0x27a40010  # 8006efd8
    .word 0x00402821  # 8006efdc
    .word 0x24020010  # 8006efe0
    .word 0xa7a20014  # 8006efe4
    .word 0x24020001  # 8006efe8
    .word 0xafbf0020  # 8006efec
    .word 0xa7b00010  # 8006eff0
    .word 0xa7b10012  # 8006eff4
    .word 0x0c01bfe5  # 8006eff8
    .word 0xa7a20016  # 8006effc
    .word 0x02002021  # 8006f000
    .word 0x0c01bc56  # 8006f004
    .word 0x02202821  # 8006f008
    .word 0x3042ffff  # 8006f00c
    .word 0x8fbf0020  # 8006f010
    .word 0x8fb1001c  # 8006f014
    .word 0x8fb00018  # 8006f018
    .word 0x27bd0028  # 8006f01c
    .word 0x03e00008  # 8006f020
    .word 0x00000000  # 8006f024
