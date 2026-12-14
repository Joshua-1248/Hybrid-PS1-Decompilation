.set noreorder
.set noat

.section .text.setdispmask,"ax",@progbits
.balign 4

.globl SetDispMask
SetDispMask:
    .word 0x27bdffe0  # 8006fc34
    .word 0xafb10014  # 8006fc38
    .word 0x3c11800a  # 8006fc3c
    .word 0x2631c172  # 8006fc40
    .word 0xafbf0018  # 8006fc44
    .word 0xafb00010  # 8006fc48
    .word 0x92220000  # 8006fc4c
    .word 0x00000000  # 8006fc50
    .word 0x2c420002  # 8006fc54
    .word 0x14400008  # 8006fc58
    .word 0x00808021  # 8006fc5c
    .word 0x3c048001  # 8006fc60
    .word 0x24845c38  # 8006fc64
    .word 0x3c02800a  # 8006fc68
    .word 0x8c42c16c  # 8006fc6c
    .word 0x00000000  # 8006fc70
    .word 0x0040f809  # 8006fc74
    .word 0x02002821  # 8006fc78
    .word 0x16000004  # 8006fc7c
    .word 0x2624006a  # 8006fc80
    .word 0x2405ffff  # 8006fc84
    .word 0x0c01ca1e  # 8006fc88
    .word 0x24060014  # 8006fc8c
    .word 0x3c040300  # 8006fc90
    .word 0x3c02800a  # 8006fc94
    .word 0x8c42c168  # 8006fc98
    .word 0x12000002  # 8006fc9c
    .word 0x34840001  # 8006fca0
    .word 0x3c040300  # 8006fca4
    .word 0x8c420010  # 8006fca8
    .word 0x00000000  # 8006fcac
    .word 0x0040f809  # 8006fcb0
    .word 0x00000000  # 8006fcb4
    .word 0x8fbf0018  # 8006fcb8
    .word 0x8fb10014  # 8006fcbc
    .word 0x8fb00010  # 8006fcc0
    .word 0x27bd0020  # 8006fcc4
    .word 0x03e00008  # 8006fcc8
    .word 0x00000000  # 8006fccc
