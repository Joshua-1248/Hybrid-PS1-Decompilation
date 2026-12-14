.set noreorder
.set noat

.section .text.ExitCard,"ax",@progbits
.balign 4

.globl _ExitCard
_ExitCard:
    .word 0x3c01800a  # 800857f0
    .word 0xac3fe714  # 800857f4
    .word 0x0c01b264  # 800857f8
    .word 0x00000000  # 800857fc
    .word 0x240a00b0  # 80085800
    .word 0x0140f809  # 80085804
    .word 0x24090056  # 80085808
    .word 0x3c0a8008  # 8008580c
    .word 0x3c098008  # 80085810
    .word 0x8c420018  # 80085814
    .word 0x254a5858  # 80085818
    .word 0x25295864  # 8008581c
    .word 0x8d430000  # 80085820
    .word 0x254a0004  # 80085824
    .word 0x24420004  # 80085828
    .word 0x1549fffc  # 8008582c
    .word 0xac43006c  # 80085830
    .word 0x0c01b4d1  # 80085834
    .word 0x00000000  # 80085838
    .word 0x0c01b268  # 8008583c
    .word 0x00000000  # 80085840
    .word 0x3c1f800a  # 80085844
    .word 0x8fffe714  # 80085848
    .word 0x00000000  # 8008584c
    .word 0x03e00008  # 80085850
    .word 0x00000000  # 80085854
