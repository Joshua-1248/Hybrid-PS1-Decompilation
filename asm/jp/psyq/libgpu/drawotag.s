.set noreorder
.set noat

.section .text.drawotag,"ax",@progbits
.balign 4

.globl DrawOTag
DrawOTag:
    .word 0x3c02800a  # 800702d0
    .word 0x9042c172  # 800702d4
    .word 0x27bdffe8  # 800702d8
    .word 0xafb00010  # 800702dc
    .word 0x00808021  # 800702e0
    .word 0x2c420002  # 800702e4
    .word 0x14400008  # 800702e8
    .word 0xafbf0014  # 800702ec
    .word 0x3c048001  # 800702f0
    .word 0x24845ce4  # 800702f4
    .word 0x3c02800a  # 800702f8
    .word 0x8c42c16c  # 800702fc
    .word 0x00000000  # 80070300
    .word 0x0040f809  # 80070304
    .word 0x02002821  # 80070308
    .word 0x02002821  # 8007030c
    .word 0x3c02800a  # 80070310
    .word 0x8c42c168  # 80070314
    .word 0x00003021  # 80070318
    .word 0x8c440018  # 8007031c
    .word 0x8c420008  # 80070320
    .word 0x00000000  # 80070324
    .word 0x0040f809  # 80070328
    .word 0x00003821  # 8007032c
    .word 0x8fbf0014  # 80070330
    .word 0x8fb00010  # 80070334
    .word 0x27bd0018  # 80070338
    .word 0x03e00008  # 8007033c
    .word 0x00000000  # 80070340
