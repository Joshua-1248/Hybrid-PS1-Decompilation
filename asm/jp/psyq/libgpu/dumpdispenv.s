.set noreorder
.set noat

.section .text.dumpdispenv,"ax",@progbits
.balign 4

.globl DumpDispEnv
DumpDispEnv:
    .word 0x27bdffe0  # 8006f764
    .word 0xafb00018  # 8006f768
    .word 0x00808021  # 8006f76c
    .word 0xafbf001c  # 8006f770
    .word 0x86050000  # 8006f774
    .word 0x86060002  # 8006f778
    .word 0x86070004  # 8006f77c
    .word 0x86020006  # 8006f780
    .word 0x3c03800a  # 8006f784
    .word 0x8c63c16c  # 8006f788
    .word 0x3c048001  # 8006f78c
    .word 0x24845b0c  # 8006f790
    .word 0x0060f809  # 8006f794
    .word 0xafa20010  # 8006f798
    .word 0x86050008  # 8006f79c
    .word 0x8606000a  # 8006f7a0
    .word 0x8607000c  # 8006f7a4
    .word 0x8602000e  # 8006f7a8
    .word 0x3c03800a  # 8006f7ac
    .word 0x8c63c16c  # 8006f7b0
    .word 0x3c048001  # 8006f7b4
    .word 0x24845b28  # 8006f7b8
    .word 0x0060f809  # 8006f7bc
    .word 0xafa20010  # 8006f7c0
    .word 0x92050010  # 8006f7c4
    .word 0x3c02800a  # 8006f7c8
    .word 0x8c42c16c  # 8006f7cc
    .word 0x3c048001  # 8006f7d0
    .word 0x24845b44  # 8006f7d4
    .word 0x0040f809  # 8006f7d8
    .word 0x00000000  # 8006f7dc
    .word 0x92050011  # 8006f7e0
    .word 0x3c02800a  # 8006f7e4
    .word 0x8c42c16c  # 8006f7e8
    .word 0x3c048001  # 8006f7ec
    .word 0x24845b50  # 8006f7f0
    .word 0x0040f809  # 8006f7f4
    .word 0x00000000  # 8006f7f8
    .word 0x8fbf001c  # 8006f7fc
    .word 0x8fb00018  # 8006f800
    .word 0x27bd0020  # 8006f804
    .word 0x03e00008  # 8006f808
    .word 0x00000000  # 8006f80c
