.set noreorder
.set noat

.section .text.PadInit,"ax",@progbits
.balign 4

.globl PadInit
PadInit:
    .word 0x00000000  # 8006d470
    .word 0x27bdffe8  # 8006d474
    .word 0x2402ffff  # 8006d478
    .word 0xafbf0010  # 8006d47c
    .word 0x3c018010  # 8006d480
    .word 0xac2410b4  # 8006d484
    .word 0x3c01800d  # 8006d488
    .word 0xac227b88  # 8006d48c
    .word 0x0c01b5c4  # 8006d490
    .word 0x00000000  # 8006d494
    .word 0x3c042000  # 8006d498
    .word 0x3c05800d  # 8006d49c
    .word 0x24a57b88  # 8006d4a0
    .word 0x0c01b3d5  # 8006d4a4
    .word 0x34840001  # 8006d4a8
    .word 0x0c01b298  # 8006d4ac
    .word 0x00002021  # 8006d4b0
    .word 0x8fbf0010  # 8006d4b4
    .word 0x27bd0018  # 8006d4b8
    .word 0x03e00008  # 8006d4bc
    .word 0x00000000  # 8006d4c0
