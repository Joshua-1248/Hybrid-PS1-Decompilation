.set noreorder
.set noat

.section .text.StopCARD,"ax",@progbits
.balign 4

.globl StopCARD
StopCARD:
    .word 0x27bdffe8  # 80085798
    .word 0xafbf0010  # 8008579c
    .word 0x0c0215f8  # 800857a0
    .word 0x00000000  # 800857a4
    .word 0x0c0215fc  # 800857a8
    .word 0x00000000  # 800857ac
    .word 0x8fbf0010  # 800857b0
    .word 0x27bd0018  # 800857b4
    .word 0x03e00008  # 800857b8
    .word 0x00000000  # 800857bc
