.set noreorder
.set noat

.section .text.StartPAD,"ax",@progbits
.balign 4

.globl StartPAD
StartPAD:
    .word 0x27bdffe8  # 8006d08c
    .word 0xafbf0010  # 8006d090
    .word 0x0c01b499  # 8006d094
    .word 0x00000000  # 8006d098
    .word 0x0c01b298  # 8006d09c
    .word 0x00002021  # 8006d0a0
    .word 0x0c01b4ad  # 8006d0a4
    .word 0x00000000  # 8006d0a8
    .word 0x8fbf0010  # 8006d0ac
    .word 0x27bd0018  # 8006d0b0
    .word 0x03e00008  # 8006d0b4
    .word 0x00000000  # 8006d0b8
