.set noreorder
.set noat

.section .text.SpuSetTransferMode,"ax",@progbits
.balign 4

.globl SpuSetTransferMode
SpuSetTransferMode:
    .word 0x10800005  # 800816f0
    .word 0x24020001  # 800816f4
    .word 0x14820004  # 800816f8
    .word 0x00001021  # 800816fc
    .word 0x080205c3  # 80081700
    .word 0x24020001  # 80081704
    .word 0x00001021  # 80081708
    .word 0x3c01800a  # 8008170c
    .word 0xac24c2fc  # 80081710
    .word 0x3c01800a  # 80081714
    .word 0xac22c2ac  # 80081718
    .word 0x03e00008  # 8008171c
    .word 0x00000000  # 80081720
