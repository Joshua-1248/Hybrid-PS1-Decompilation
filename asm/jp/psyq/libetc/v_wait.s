.set noreorder
.set noat

.section .text.v_wait,"ax",@progbits
.balign 4

.globl v_wait
v_wait:
    .word 0x27bdffe0  # 8006d664
    .word 0x00052bc0  # 8006d668
    .word 0xafa50010  # 8006d66c
    .word 0x3c028009  # 8006d670
    .word 0x8c427dcc  # 8006d674
    .word 0x00000000  # 8006d678
    .word 0x0044102a  # 8006d67c
    .word 0x1040001b  # 8006d680
    .word 0xafbf0018  # 8006d684
    .word 0x2403ffff  # 8006d688
    .word 0x8fa20010  # 8006d68c
    .word 0x00000000  # 8006d690
    .word 0x2442ffff  # 8006d694
    .word 0xafa20010  # 8006d698
    .word 0x8fa20010  # 8006d69c
    .word 0x00000000  # 8006d6a0
    .word 0x1443000c  # 8006d6a4
    .word 0x00000000  # 8006d6a8
    .word 0x3c048001  # 8006d6ac
    .word 0x248459e4  # 8006d6b0
    .word 0x0c021334  # 8006d6b4
    .word 0x00000000  # 8006d6b8
    .word 0x0c01b298  # 8006d6bc
    .word 0x00002021  # 8006d6c0
    .word 0x24040003  # 8006d6c4
    .word 0x0c01b5c0  # 8006d6c8
    .word 0x00002821  # 8006d6cc
    .word 0x0801b5bc  # 8006d6d0
    .word 0x00000000  # 8006d6d4
    .word 0x3c028009  # 8006d6d8
    .word 0x8c427dcc  # 8006d6dc
    .word 0x00000000  # 8006d6e0
    .word 0x0044102a  # 8006d6e4
    .word 0x1440ffe8  # 8006d6e8
    .word 0x00000000  # 8006d6ec
    .word 0x8fbf0018  # 8006d6f0
    .word 0x27bd0020  # 8006d6f4
    .word 0x03e00008  # 8006d6f8
    .word 0x00000000  # 8006d6fc
