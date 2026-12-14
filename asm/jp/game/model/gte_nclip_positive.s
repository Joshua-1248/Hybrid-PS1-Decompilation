.set noreorder
.set noat

.section .text.gte_nclip_positive,"ax",@progbits
.balign 4

.globl gte_nclip_positive
gte_nclip_positive:
    .word 0x27bdfff8  # 80029d6c
    .word 0x48846000  # 80029d70
    .word 0x48867000  # 80029d74
    .word 0x48856800  # 80029d78
    .word 0x00000000  # 80029d7c
    .word 0x00000000  # 80029d80
    .word 0x4b400006  # 80029d84
    .word 0xebb80000  # 80029d88
    .word 0x8fa20000  # 80029d8c
    .word 0x00000000  # 80029d90
    .word 0x0002102a  # 80029d94
    .word 0x27bd0008  # 80029d98
    .word 0x03e00008  # 80029d9c
    .word 0x00000000  # 80029da0
