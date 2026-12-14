.set noreorder
.set noat

.section .text.settexwindow,"ax",@progbits
.balign 4

.globl SetTexWindow
SetTexWindow:
    .word 0x27bdffe8  # 80070aac
    .word 0xafb00010  # 80070ab0
    .word 0x00808021  # 80070ab4
    .word 0x24020002  # 80070ab8
    .word 0x00a02021  # 80070abc
    .word 0xafbf0014  # 80070ac0
    .word 0x0c01c4c4  # 80070ac4
    .word 0xa2020003  # 80070ac8
    .word 0xae020004  # 80070acc
    .word 0xae000008  # 80070ad0
    .word 0x8fbf0014  # 80070ad4
    .word 0x8fb00010  # 80070ad8
    .word 0x27bd0018  # 80070adc
    .word 0x03e00008  # 80070ae0
    .word 0x00000000  # 80070ae4
