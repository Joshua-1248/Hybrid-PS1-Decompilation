.set noreorder
.set noat

.section .text.setdrawoffset,"ax",@progbits
.balign 4

.globl SetDrawOffset
SetDrawOffset:
    .word 0x27bdffe8  # 80070b6c
    .word 0xafb00010  # 80070b70
    .word 0x00808021  # 80070b74
    .word 0x24020002  # 80070b78
    .word 0xafbf0014  # 80070b7c
    .word 0xa2020003  # 80070b80
    .word 0x84a40000  # 80070b84
    .word 0x84a50002  # 80070b88
    .word 0x0c01c4b3  # 80070b8c
    .word 0x00000000  # 80070b90
    .word 0xae020004  # 80070b94
    .word 0xae000008  # 80070b98
    .word 0x8fbf0014  # 80070b9c
    .word 0x8fb00010  # 80070ba0
    .word 0x27bd0018  # 80070ba4
    .word 0x03e00008  # 80070ba8
    .word 0x00000000  # 80070bac
