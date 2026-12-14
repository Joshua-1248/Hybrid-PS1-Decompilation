.set noreorder
.set noat

.section .text.card_clear,"ax",@progbits
.balign 4

.globl _card_clear
_card_clear:
    .word 0x27bdffe8  # 800856b0
    .word 0xafb00010  # 800856b4
    .word 0xafbf0014  # 800856b8
    .word 0x0c0215be  # 800856bc
    .word 0x00808021  # 800856c0
    .word 0x02002021  # 800856c4
    .word 0x2405003f  # 800856c8
    .word 0x0c0215ba  # 800856cc
    .word 0x00003021  # 800856d0
    .word 0x8fbf0014  # 800856d4
    .word 0x8fb00010  # 800856d8
    .word 0x27bd0018  # 800856dc
    .word 0x03e00008  # 800856e0
    .word 0x00000000  # 800856e4
