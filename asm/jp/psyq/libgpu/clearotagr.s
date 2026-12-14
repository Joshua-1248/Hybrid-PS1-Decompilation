.set noreorder
.set noat

.section .text.clearotagr,"ax",@progbits
.balign 4

.globl ClearOTagR
ClearOTagR:
    .word 0x3c02800a  # 800701d8
    .word 0x9042c172  # 800701dc
    .word 0x27bdffe0  # 800701e0
    .word 0xafb00010  # 800701e4
    .word 0x00808021  # 800701e8
    .word 0xafb10014  # 800701ec
    .word 0x00a08821  # 800701f0
    .word 0x2c420002  # 800701f4
    .word 0x14400009  # 800701f8
    .word 0xafbf0018  # 800701fc
    .word 0x3c048001  # 80070200
    .word 0x24845ccc  # 80070204
    .word 0x02002821  # 80070208
    .word 0x3c02800a  # 8007020c
    .word 0x8c42c16c  # 80070210
    .word 0x00000000  # 80070214
    .word 0x0040f809  # 80070218
    .word 0x02203021  # 8007021c
    .word 0x3c02800a  # 80070220
    .word 0x8c42c168  # 80070224
    .word 0x02002021  # 80070228
    .word 0x8c42002c  # 8007022c
    .word 0x00000000  # 80070230
    .word 0x0040f809  # 80070234
    .word 0x02202821  # 80070238
    .word 0x3c0400ff  # 8007023c
    .word 0x3484ffff  # 80070240
    .word 0x02001021  # 80070244
    .word 0x3c03800a  # 80070248
    .word 0x2463c22c  # 8007024c
    .word 0x00641824  # 80070250
    .word 0xac430000  # 80070254
    .word 0x8fbf0018  # 80070258
    .word 0x8fb10014  # 8007025c
    .word 0x8fb00010  # 80070260
    .word 0x27bd0020  # 80070264
    .word 0x03e00008  # 80070268
    .word 0x00000000  # 8007026c
