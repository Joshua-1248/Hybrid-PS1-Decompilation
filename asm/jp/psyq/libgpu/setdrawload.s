.set noreorder
.set noat

.section .text.setdrawload,"ax",@progbits
.balign 4

.globl SetDrawLoad
SetDrawLoad:
    .word 0x84a30004  # 8006f5ac
    .word 0x84a20006  # 8006f5b0
    .word 0x00000000  # 8006f5b4
    .word 0x00620018  # 8006f5b8
    .word 0x00003012  # 8006f5bc
    .word 0x24c20001  # 8006f5c0
    .word 0x00021fc2  # 8006f5c4
    .word 0x00431021  # 8006f5c8
    .word 0x00021043  # 8006f5cc
    .word 0x24430004  # 8006f5d0
    .word 0x2c42000d  # 8006f5d4
    .word 0x14400002  # 8006f5d8
    .word 0x3c02a000  # 8006f5dc
    .word 0x00001821  # 8006f5e0
    .word 0xa0830003  # 8006f5e4
    .word 0xac820004  # 8006f5e8
    .word 0x8ca20000  # 8006f5ec
    .word 0x00000000  # 8006f5f0
    .word 0xac820008  # 8006f5f4
    .word 0x8ca20004  # 8006f5f8
    .word 0x00000000  # 8006f5fc
    .word 0xac82000c  # 8006f600
    .word 0x00031080  # 8006f604
    .word 0x00821021  # 8006f608
    .word 0x3c030100  # 8006f60c
    .word 0x03e00008  # 8006f610
    .word 0xac430000  # 8006f614
