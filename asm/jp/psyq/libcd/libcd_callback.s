.set noreorder
.set noat

.section .text.libcd_callback,"ax",@progbits
.balign 4

.globl libcd_callback
libcd_callback:
    .word 0x3c02800a  # 800839cc
    .word 0x8c42cfb4  # 800839d0
    .word 0x27bdffd8  # 800839d4
    .word 0xafb10014  # 800839d8
    .word 0x3c11800a  # 800839dc
    .word 0x2631cfcd  # 800839e0
    .word 0xafbf0020  # 800839e4
    .word 0xafb3001c  # 800839e8
    .word 0xafb20018  # 800839ec
    .word 0xafb00010  # 800839f0
    .word 0x90420000  # 800839f4
    .word 0x2633ffff  # 800839f8
    .word 0x30520003  # 800839fc
    .word 0x0c0208b6  # 80083a00
    .word 0x00000000  # 80083a04
    .word 0x00408021  # 80083a08
    .word 0x1200001c  # 80083a0c
    .word 0x32020004  # 80083a10
    .word 0x1040000c  # 80083a14
    .word 0x32020002  # 80083a18
    .word 0x3c02800a  # 80083a1c
    .word 0x8c42ccf0  # 80083a20
    .word 0x00000000  # 80083a24
    .word 0x10400006  # 80083a28
    .word 0x00000000  # 80083a2c
    .word 0x92240000  # 80083a30
    .word 0x3c05800e  # 80083a34
    .word 0x24a58150  # 80083a38
    .word 0x0040f809  # 80083a3c
    .word 0x00000000  # 80083a40
    .word 0x32020002  # 80083a44
    .word 0x1040ffed  # 80083a48
    .word 0x00000000  # 80083a4c
    .word 0x3c02800a  # 80083a50
    .word 0x8c42ccec  # 80083a54
    .word 0x00000000  # 80083a58
    .word 0x1040ffe8  # 80083a5c
    .word 0x00000000  # 80083a60
    .word 0x92640000  # 80083a64
    .word 0x3c05800e  # 80083a68
    .word 0x24a58148  # 80083a6c
    .word 0x0040f809  # 80083a70
    .word 0x00000000  # 80083a74
    .word 0x08020e80  # 80083a78
    .word 0x00000000  # 80083a7c
    .word 0x3c02800a  # 80083a80
    .word 0x8c42cfb4  # 80083a84
    .word 0x00000000  # 80083a88
    .word 0xa0520000  # 80083a8c
    .word 0x8fbf0020  # 80083a90
    .word 0x8fb3001c  # 80083a94
    .word 0x8fb20018  # 80083a98
    .word 0x8fb10014  # 80083a9c
    .word 0x8fb00010  # 80083aa0
    .word 0x27bd0028  # 80083aa4
    .word 0x03e00008  # 80083aa8
    .word 0x00000000  # 80083aac
