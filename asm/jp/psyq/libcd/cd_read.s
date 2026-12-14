.set noreorder
.set noat

.section .text.cd_read,"ax",@progbits
.balign 4

.globl cd_read
cd_read:
    .word 0x27bdffd8  # 800843d0
    .word 0xafb1001c  # 800843d4
    .word 0x00808821  # 800843d8
    .word 0x00a02021  # 800843dc
    .word 0x27a50010  # 800843e0
    .word 0xafb00018  # 800843e4
    .word 0xafbf0020  # 800843e8
    .word 0x0c020855  # 800843ec
    .word 0x00c08021  # 800843f0
    .word 0x24040002  # 800843f4
    .word 0x27a50010  # 800843f8
    .word 0x0c020742  # 800843fc
    .word 0x00003021  # 80084400
    .word 0x02202021  # 80084404
    .word 0x02002821  # 80084408
    .word 0x0c0212ae  # 8008440c
    .word 0x24060080  # 80084410
    .word 0x00002021  # 80084414
    .word 0x0c0212ef  # 80084418
    .word 0x00002821  # 8008441c
    .word 0x2c420001  # 80084420
    .word 0x8fbf0020  # 80084424
    .word 0x8fb1001c  # 80084428
    .word 0x8fb00018  # 8008442c
    .word 0x27bd0028  # 80084430
    .word 0x03e00008  # 80084434
    .word 0x00000000  # 80084438
