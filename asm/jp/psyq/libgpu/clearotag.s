.set noreorder
.set noat

.section .text.clearotag,"ax",@progbits
.balign 4

.globl ClearOTag
ClearOTag:
    .word 0x3c02800a  # 80070120
    .word 0x9042c172  # 80070124
    .word 0x27bdffe0  # 80070128
    .word 0xafb00010  # 8007012c
    .word 0x00808021  # 80070130
    .word 0xafb10014  # 80070134
    .word 0x00a08821  # 80070138
    .word 0x2c420002  # 8007013c
    .word 0x14400008  # 80070140
    .word 0xafbf0018  # 80070144
    .word 0x3c02800a  # 80070148
    .word 0x8c42c16c  # 8007014c
    .word 0x3c048001  # 80070150
    .word 0x24845cb4  # 80070154
    .word 0x02002821  # 80070158
    .word 0x0040f809  # 8007015c
    .word 0x02203021  # 80070160
    .word 0x2631ffff  # 80070164
    .word 0x1220000f  # 80070168
    .word 0x3c0300ff  # 8007016c
    .word 0x3c0500ff  # 80070170
    .word 0x34a5ffff  # 80070174
    .word 0x3c06ff00  # 80070178
    .word 0x2631ffff  # 8007017c
    .word 0x26040004  # 80070180
    .word 0xa2000003  # 80070184
    .word 0x8e020000  # 80070188
    .word 0x00851824  # 8007018c
    .word 0x00461024  # 80070190
    .word 0x00431025  # 80070194
    .word 0xae020000  # 80070198
    .word 0x1620fff7  # 8007019c
    .word 0x00808021  # 800701a0
    .word 0x3c0300ff  # 800701a4
    .word 0x3463ffff  # 800701a8
    .word 0x3c02800a  # 800701ac
    .word 0x2442c22c  # 800701b0
    .word 0x00431024  # 800701b4
    .word 0xae020000  # 800701b8
    .word 0x02001021  # 800701bc
    .word 0x8fbf0018  # 800701c0
    .word 0x8fb10014  # 800701c4
    .word 0x8fb00010  # 800701c8
    .word 0x27bd0020  # 800701cc
    .word 0x03e00008  # 800701d0
    .word 0x00000000  # 800701d4
