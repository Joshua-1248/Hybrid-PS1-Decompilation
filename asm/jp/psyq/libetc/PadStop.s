.set noreorder
.set noat

.section .text.PadStop,"ax",@progbits
.balign 4

.globl PadStop
PadStop:
    .word 0x27bdffe8  # 8006d4ec
    .word 0xafbf0010  # 8006d4f0
    .word 0x0c01b42f  # 8006d4f4
    .word 0x00000000  # 8006d4f8
    .word 0x8fbf0010  # 8006d4fc
    .word 0x27bd0018  # 8006d500
    .word 0x03e00008  # 8006d504
    .word 0x00000000  # 8006d508
