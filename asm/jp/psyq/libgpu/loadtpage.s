.set noreorder
.set noat

.section .text.loadtpage,"ax",@progbits
.balign 4

.globl LoadTPage
LoadTPage:
    .word 0x27bdffd0  # 8006ee6c
    .word 0xafb30024  # 8006ee70
    .word 0x8fb30040  # 8006ee74
    .word 0x8fa30044  # 8006ee78
    .word 0x8fa20048  # 8006ee7c
    .word 0x00804021  # 8006ee80
    .word 0xafb00018  # 8006ee84
    .word 0x00a08021  # 8006ee88
    .word 0xafb20020  # 8006ee8c
    .word 0x00c09021  # 8006ee90
    .word 0xafb1001c  # 8006ee94
    .word 0x00e08821  # 8006ee98
    .word 0xafbf0028  # 8006ee9c
    .word 0xa7b10010  # 8006eea0
    .word 0xa7a20016  # 8006eea4
    .word 0x24020001  # 8006eea8
    .word 0x12020013  # 8006eeac
    .word 0xa7b30012  # 8006eeb0
    .word 0x2a020002  # 8006eeb4
    .word 0x10400005  # 8006eeb8
    .word 0x00000000  # 8006eebc
    .word 0x12000008  # 8006eec0
    .word 0x27a40010  # 8006eec4
    .word 0x0801bbc6  # 8006eec8
    .word 0x00000000  # 8006eecc
    .word 0x24020002  # 8006eed0
    .word 0x1202000e  # 8006eed4
    .word 0x27a40010  # 8006eed8
    .word 0x0801bbc6  # 8006eedc
    .word 0x00000000  # 8006eee0
    .word 0x04610002  # 8006eee4
    .word 0x00601021  # 8006eee8
    .word 0x24620003  # 8006eeec
    .word 0x00021083  # 8006eef0
    .word 0x0801bbc5  # 8006eef4
    .word 0xa7a20014  # 8006eef8
    .word 0x000317c2  # 8006eefc
    .word 0x00621021  # 8006ef00
    .word 0x00021043  # 8006ef04
    .word 0x0801bbc5  # 8006ef08
    .word 0xa7a20014  # 8006ef0c
    .word 0xa7a30014  # 8006ef10
    .word 0x27a40010  # 8006ef14
    .word 0x0c01bfe5  # 8006ef18
    .word 0x01002821  # 8006ef1c
    .word 0x02002021  # 8006ef20
    .word 0x02402821  # 8006ef24
    .word 0x02203021  # 8006ef28
    .word 0x0c01bc47  # 8006ef2c
    .word 0x02603821  # 8006ef30
    .word 0x3042ffff  # 8006ef34
    .word 0x8fbf0028  # 8006ef38
    .word 0x8fb30024  # 8006ef3c
    .word 0x8fb20020  # 8006ef40
    .word 0x8fb1001c  # 8006ef44
    .word 0x8fb00018  # 8006ef48
    .word 0x27bd0030  # 8006ef4c
    .word 0x03e00008  # 8006ef50
    .word 0x00000000  # 8006ef54
