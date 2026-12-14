.set noreorder
.set noat

.section .text.InitCARD,"ax",@progbits
.balign 4

.globl InitCARD
InitCARD:
    .word 0x27bdffe8  # 80085708
    .word 0xafb00010  # 8008570c
    .word 0x00808021  # 80085710
    .word 0xafbf0014  # 80085714
    .word 0x0c01b298  # 80085718
    .word 0x00002021  # 8008571c
    .word 0x0c01b264  # 80085720
    .word 0x00000000  # 80085724
    .word 0x0c01b3d1  # 80085728
    .word 0x00000000  # 8008572c
    .word 0x14400002  # 80085730
    .word 0x00000000  # 80085734
    .word 0x00008021  # 80085738
    .word 0x0c0215f0  # 8008573c
    .word 0x02002021  # 80085740
    .word 0x0c01b268  # 80085744
    .word 0x00000000  # 80085748
    .word 0x8fbf0014  # 8008574c
    .word 0x8fb00010  # 80085750
    .word 0x27bd0018  # 80085754
    .word 0x03e00008  # 80085758
    .word 0x00000000  # 8008575c
