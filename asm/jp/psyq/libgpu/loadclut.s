.set noreorder
.set noat

.section .text.loadclut,"ax",@progbits
.balign 4

.globl LoadClut
LoadClut:
    .word 0x27bdffd8  # 8006ef58
    .word 0x00801021  # 8006ef5c
    .word 0xafb00018  # 8006ef60
    .word 0x00a08021  # 8006ef64
    .word 0xafb1001c  # 8006ef68
    .word 0x00c08821  # 8006ef6c
    .word 0x27a40010  # 8006ef70
    .word 0x00402821  # 8006ef74
    .word 0x24020100  # 8006ef78
    .word 0xa7a20014  # 8006ef7c
    .word 0x24020001  # 8006ef80
    .word 0xafbf0020  # 8006ef84
    .word 0xa7b00010  # 8006ef88
    .word 0xa7b10012  # 8006ef8c
    .word 0x0c01bfe5  # 8006ef90
    .word 0xa7a20016  # 8006ef94
    .word 0x02002021  # 8006ef98
    .word 0x0c01bc56  # 8006ef9c
    .word 0x02202821  # 8006efa0
    .word 0x3042ffff  # 8006efa4
    .word 0x8fbf0020  # 8006efa8
    .word 0x8fb1001c  # 8006efac
    .word 0x8fb00018  # 8006efb0
    .word 0x27bd0028  # 8006efb4
    .word 0x03e00008  # 8006efb8
    .word 0x00000000  # 8006efbc
