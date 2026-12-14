.set noreorder
.set noat

.section .text.PadRead,"ax",@progbits
.balign 4

.globl PadRead
PadRead:
    .word 0x27bdffe8  # 8006d4c4
    .word 0xafbf0010  # 8006d4c8
    .word 0x0c01b543  # 8006d4cc
    .word 0x00000000  # 8006d4d0
    .word 0x3c02800d  # 8006d4d4
    .word 0x8c427b88  # 8006d4d8
    .word 0x8fbf0010  # 8006d4dc
    .word 0x00021027  # 8006d4e0
    .word 0x03e00008  # 8006d4e4
    .word 0x27bd0018  # 8006d4e8
