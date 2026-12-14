.set noreorder
.set noat

.section .text._addque,"ax",@progbits
.balign 4

.globl _addque
_addque:
    .word 0x27bdffe8  # 80071d68
    .word 0xafbf0010  # 80071d6c
    .word 0x00c03821  # 80071d70
    .word 0x0c01c763  # 80071d74
    .word 0x00003021  # 80071d78
    .word 0x8fbf0010  # 80071d7c
    .word 0x27bd0018  # 80071d80
    .word 0x03e00008  # 80071d84
    .word 0x00000000  # 80071d88
