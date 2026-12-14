.set noreorder
.set noat

.section .text.cd_vol,"ax",@progbits
.balign 4

.globl CD_vol
CD_vol:
    .word 0x3c03800a  # 800831c8
    .word 0x8c63cfb4  # 800831cc
    .word 0x24020002  # 800831d0
    .word 0xa0620000  # 800831d4
    .word 0x3c03800a  # 800831d8
    .word 0x8c63cfbc  # 800831dc
    .word 0x90820000  # 800831e0
    .word 0x00000000  # 800831e4
    .word 0xa0620000  # 800831e8
    .word 0x3c03800a  # 800831ec
    .word 0x8c63cfc0  # 800831f0
    .word 0x90820001  # 800831f4
    .word 0x00000000  # 800831f8
    .word 0xa0620000  # 800831fc
    .word 0x3c03800a  # 80083200
    .word 0x8c63cfb4  # 80083204
    .word 0x24020003  # 80083208
    .word 0xa0620000  # 8008320c
    .word 0x3c03800a  # 80083210
    .word 0x8c63cfb8  # 80083214
    .word 0x90820002  # 80083218
    .word 0x00000000  # 8008321c
    .word 0xa0620000  # 80083220
    .word 0x3c03800a  # 80083224
    .word 0x8c63cfbc  # 80083228
    .word 0x90820003  # 8008322c
    .word 0x00000000  # 80083230
    .word 0xa0620000  # 80083234
    .word 0x3c03800a  # 80083238
    .word 0x8c63cfc0  # 8008323c
    .word 0x24020020  # 80083240
    .word 0xa0620000  # 80083244
    .word 0x03e00008  # 80083248
    .word 0x00001021  # 8008324c
