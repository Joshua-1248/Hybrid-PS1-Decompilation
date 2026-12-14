.set noreorder
.set noat

.section .text.initgeom,"ax",@progbits
.balign 4

.globl InitGeom
InitGeom:
    .word 0x3c018009  # 8006e2b4
    .word 0xac3f7e00  # 8006e2b8
    .word 0x0c01bb73  # 8006e2bc
    .word 0x00000000  # 8006e2c0
    .word 0x3c1f8009  # 8006e2c4
    .word 0x8fff7e00  # 8006e2c8
    .word 0x00000000  # 8006e2cc
    .word 0x40026000  # 8006e2d0
    .word 0x3c034000  # 8006e2d4
    .word 0x00431025  # 8006e2d8
    .word 0x40826000  # 8006e2dc
    .word 0x00000000  # 8006e2e0
    .word 0x24080155  # 8006e2e4
    .word 0x48c8e800  # 8006e2e8
    .word 0x00000000  # 8006e2ec
    .word 0x24080100  # 8006e2f0
    .word 0x48c8f000  # 8006e2f4
    .word 0x00000000  # 8006e2f8
    .word 0x240803e8  # 8006e2fc
    .word 0x48c8d000  # 8006e300
    .word 0x00000000  # 8006e304
    .word 0x2408ef9e  # 8006e308
    .word 0x48c8d800  # 8006e30c
    .word 0x00000000  # 8006e310
    .word 0x3c080140  # 8006e314
    .word 0x48c8e000  # 8006e318
    .word 0x00000000  # 8006e31c
    .word 0x48c0c000  # 8006e320
    .word 0x48c0c800  # 8006e324
    .word 0x00000000  # 8006e328
    .word 0x03e00008  # 8006e32c
    .word 0x00000000  # 8006e330
