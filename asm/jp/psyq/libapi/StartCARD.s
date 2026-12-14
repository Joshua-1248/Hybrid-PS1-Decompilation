.set noreorder
.set noat

.section .text.StartCARD,"ax",@progbits
.balign 4

.globl StartCARD
StartCARD:
    .word 0x27bdffe8  # 80085760
    .word 0xafbf0010  # 80085764
    .word 0x0c01b264  # 80085768
    .word 0x00000000  # 8008576c
    .word 0x0c0215f4  # 80085770
    .word 0x00000000  # 80085774
    .word 0x0c01b298  # 80085778
    .word 0x00002021  # 8008577c
    .word 0x0c01b268  # 80085780
    .word 0x00000000  # 80085784
    .word 0x8fbf0010  # 80085788
    .word 0x27bd0018  # 8008578c
    .word 0x03e00008  # 80085790
    .word 0x00000000  # 80085794
