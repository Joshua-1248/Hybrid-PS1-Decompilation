.set noreorder
.set noat

.section .text.remove_ChgclrPAD,"ax",@progbits
.balign 4

.globl _remove_ChgclrPAD
_remove_ChgclrPAD:
    .word 0x3c01800a  # 8006d414
    .word 0xac3fe6f4  # 8006d418
    .word 0x0c01b264  # 8006d41c
    .word 0x00000000  # 8006d420
    .word 0x240a00b0  # 8006d424
    .word 0x0140f809  # 8006d428
    .word 0x24090057  # 8006d42c
    .word 0x8c42016c  # 8006d430
    .word 0x240a0009  # 8006d434
    .word 0x2043062c  # 8006d438
    .word 0x254affff  # 8006d43c
    .word 0xac600000  # 8006d440
    .word 0x1540fffd  # 8006d444
    .word 0x24630004  # 8006d448
    .word 0x0c01b4d1  # 8006d44c
    .word 0x00000000  # 8006d450
    .word 0x0c01b268  # 8006d454
    .word 0x00000000  # 8006d458
    .word 0x3c1f800a  # 8006d45c
    .word 0x8fffe6f4  # 8006d460
    .word 0x00000000  # 8006d464
    .word 0x03e00008  # 8006d468
    .word 0x00000000  # 8006d46c
