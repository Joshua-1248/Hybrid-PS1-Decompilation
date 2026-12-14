.set noreorder
.set noat

.section .text.drawsynccallback,"ax",@progbits
.balign 4

.globl DrawSyncCallback
DrawSyncCallback:
    .word 0x3c02800a  # 8006fbd8
    .word 0x9042c172  # 8006fbdc
    .word 0x27bdffe8  # 8006fbe0
    .word 0xafb00010  # 8006fbe4
    .word 0x00808021  # 8006fbe8
    .word 0x2c420002  # 8006fbec
    .word 0x14400007  # 8006fbf0
    .word 0xafbf0014  # 8006fbf4
    .word 0x3c02800a  # 8006fbf8
    .word 0x8c42c16c  # 8006fbfc
    .word 0x3c048001  # 8006fc00
    .word 0x24845c1c  # 8006fc04
    .word 0x0040f809  # 8006fc08
    .word 0x02002821  # 8006fc0c
    .word 0x3c02800a  # 8006fc10
    .word 0x8c42c17c  # 8006fc14
    .word 0x3c01800a  # 8006fc18
    .word 0xac30c17c  # 8006fc1c
    .word 0x8fbf0014  # 8006fc20
    .word 0x8fb00010  # 8006fc24
    .word 0x27bd0018  # 8006fc28
    .word 0x03e00008  # 8006fc2c
    .word 0x00000000  # 8006fc30
