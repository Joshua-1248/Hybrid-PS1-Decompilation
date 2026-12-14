.set noreorder
.set noat

.section .text.xbuild_8006e85c,"ax",@progbits
.balign 4

.globl SetFarColor
SetFarColor:
    .word 0x00042100  # 8006e85c
    .word 0x00052900  # 8006e860
    .word 0x00063100  # 8006e864
    .word 0x48c4a800  # 8006e868
    .word 0x48c5b000  # 8006e86c
    .word 0x48c6b800  # 8006e870
    .word 0x03e00008  # 8006e874
    .word 0x00000000  # 8006e878
