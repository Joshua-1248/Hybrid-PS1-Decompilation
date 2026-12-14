.set noreorder
.set noat

.section .text.drawsync,"ax",@progbits
.balign 4

.globl DrawSync
DrawSync:
    .word 0x3c02800a  # 8006fcd0
    .word 0x9042c172  # 8006fcd4
    .word 0x27bdffe8  # 8006fcd8
    .word 0xafb00010  # 8006fcdc
    .word 0x00808021  # 8006fce0
    .word 0x2c420002  # 8006fce4
    .word 0x14400008  # 8006fce8
    .word 0xafbf0014  # 8006fcec
    .word 0x3c048001  # 8006fcf0
    .word 0x24845c4c  # 8006fcf4
    .word 0x3c02800a  # 8006fcf8
    .word 0x8c42c16c  # 8006fcfc
    .word 0x00000000  # 8006fd00
    .word 0x0040f809  # 8006fd04
    .word 0x02002821  # 8006fd08
    .word 0x3c02800a  # 8006fd0c
    .word 0x8c42c168  # 8006fd10
    .word 0x00000000  # 8006fd14
    .word 0x8c42003c  # 8006fd18
    .word 0x00000000  # 8006fd1c
    .word 0x0040f809  # 8006fd20
    .word 0x02002021  # 8006fd24
    .word 0x8fbf0014  # 8006fd28
    .word 0x8fb00010  # 8006fd2c
    .word 0x27bd0018  # 8006fd30
    .word 0x03e00008  # 8006fd34
    .word 0x00000000  # 8006fd38
