.set noreorder
.set noat

.section .text.cd_getsector,"ax",@progbits
.balign 4

.globl CD_getsector
CD_getsector:
    .word 0x3c02800a  # 800837cc
    .word 0x8c42cfb4  # 800837d0
    .word 0x3c060002  # 800837d4
    .word 0xa0400000  # 800837d8
    .word 0x3c03800a  # 800837dc
    .word 0x8c63cfc0  # 800837e0
    .word 0x24020080  # 800837e4
    .word 0xa0620000  # 800837e8
    .word 0x3c02800a  # 800837ec
    .word 0x8c42cfe8  # 800837f0
    .word 0x34c60943  # 800837f4
    .word 0xac460000  # 800837f8
    .word 0x3c03800a  # 800837fc
    .word 0x8c63cfc4  # 80083800
    .word 0x24021323  # 80083804
    .word 0xac620000  # 80083808
    .word 0x3c03800a  # 8008380c
    .word 0x8c63cfec  # 80083810
    .word 0x00000000  # 80083814
    .word 0x8c620000  # 80083818
    .word 0x00000000  # 8008381c
    .word 0x34428000  # 80083820
    .word 0xac620000  # 80083824
    .word 0x3c02800a  # 80083828
    .word 0x8c42cff0  # 8008382c
    .word 0x00000000  # 80083830
    .word 0xac440000  # 80083834
    .word 0x3c020001  # 80083838
    .word 0x3c03800a  # 8008383c
    .word 0x8c63cff4  # 80083840
    .word 0x00a22825  # 80083844
    .word 0xac650000  # 80083848
    .word 0x3c03800a  # 8008384c
    .word 0x8c63cfb4  # 80083850
    .word 0x00000000  # 80083854
    .word 0x90620000  # 80083858
    .word 0x00000000  # 8008385c
    .word 0x30420040  # 80083860
    .word 0x1040fffb  # 80083864
    .word 0x3c021100  # 80083868
    .word 0x3c03800a  # 8008386c
    .word 0x8c63cff8  # 80083870
    .word 0x00000000  # 80083874
    .word 0xac620000  # 80083878
    .word 0x3c04800a  # 8008387c
    .word 0x8c84cff8  # 80083880
    .word 0x00000000  # 80083884
    .word 0x8c820000  # 80083888
    .word 0x3c030100  # 8008388c
    .word 0x00431024  # 80083890
    .word 0x10400007  # 80083894
    .word 0x00801821  # 80083898
    .word 0x3c040100  # 8008389c
    .word 0x8c620000  # 800838a0
    .word 0x00000000  # 800838a4
    .word 0x00441024  # 800838a8
    .word 0x1440fffc  # 800838ac
    .word 0x00000000  # 800838b0
    .word 0x3c03800a  # 800838b4
    .word 0x8c63cfc4  # 800838b8
    .word 0x24021325  # 800838bc
    .word 0xac620000  # 800838c0
    .word 0x03e00008  # 800838c4
    .word 0x00001021  # 800838c8
