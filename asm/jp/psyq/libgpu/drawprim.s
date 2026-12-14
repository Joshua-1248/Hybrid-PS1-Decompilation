.set noreorder
.set noat

.section .text.drawprim,"ax",@progbits
.balign 4

.globl DrawPrim
DrawPrim:
    .word 0x27bdffe0  # 80070270
    .word 0xafb00010  # 80070274
    .word 0x00808021  # 80070278
    .word 0x3c02800a  # 8007027c
    .word 0x8c42c168  # 80070280
    .word 0xafbf0018  # 80070284
    .word 0xafb10014  # 80070288
    .word 0x8c42003c  # 8007028c
    .word 0x92110003  # 80070290
    .word 0x0040f809  # 80070294
    .word 0x00002021  # 80070298
    .word 0x3c02800a  # 8007029c
    .word 0x8c42c168  # 800702a0
    .word 0x26040004  # 800702a4
    .word 0x8c420014  # 800702a8
    .word 0x00000000  # 800702ac
    .word 0x0040f809  # 800702b0
    .word 0x02202821  # 800702b4
    .word 0x8fbf0018  # 800702b8
    .word 0x8fb10014  # 800702bc
    .word 0x8fb00010  # 800702c0
    .word 0x27bd0020  # 800702c4
    .word 0x03e00008  # 800702c8
    .word 0x00000000  # 800702cc
