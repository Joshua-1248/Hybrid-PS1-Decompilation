.set noreorder
.set noat

.section .text.StopPAD,"ax",@progbits
.balign 4

.globl StopPAD
StopPAD:
    .word 0x27bdffe8  # 8006d0bc
    .word 0xafbf0010  # 8006d0c0
    .word 0x0c01b4b2  # 8006d0c4
    .word 0x00000000  # 8006d0c8
    .word 0x0c01b49d  # 8006d0cc
    .word 0x00000000  # 8006d0d0
    .word 0x0c01b45d  # 8006d0d4
    .word 0x00000000  # 8006d0d8
    .word 0x3c018009  # 8006d0dc
    .word 0xac206c94  # 8006d0e0
    .word 0x8fbf0010  # 8006d0e4
    .word 0x27bd0018  # 8006d0e8
    .word 0x03e00008  # 8006d0ec
    .word 0x00000000  # 8006d0f0
