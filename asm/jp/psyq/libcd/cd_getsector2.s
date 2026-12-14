.set noreorder
.set noat

.section .text.cd_getsector2,"ax",@progbits
.balign 4

.globl CD_getsector2
CD_getsector2:
    .word 0x3c02800a  # 800838cc
    .word 0x8c42cfb4  # 800838d0
    .word 0x3c062102  # 800838d4
    .word 0xa0400000  # 800838d8
    .word 0x3c03800a  # 800838dc
    .word 0x8c63cfc0  # 800838e0
    .word 0x24020080  # 800838e4
    .word 0xa0620000  # 800838e8
    .word 0x3c02800a  # 800838ec
    .word 0x8c42cfe8  # 800838f0
    .word 0x34c60843  # 800838f4
    .word 0xac460000  # 800838f8
    .word 0x3c03800a  # 800838fc
    .word 0x8c63cfc4  # 80083900
    .word 0x24021325  # 80083904
    .word 0xac620000  # 80083908
    .word 0x3c03800a  # 8008390c
    .word 0x8c63cfec  # 80083910
    .word 0x00000000  # 80083914
    .word 0x8c620000  # 80083918
    .word 0x00000000  # 8008391c
    .word 0x34428000  # 80083920
    .word 0xac620000  # 80083924
    .word 0x3c02800a  # 80083928
    .word 0x8c42cff0  # 8008392c
    .word 0x00000000  # 80083930
    .word 0xac440000  # 80083934
    .word 0x3c020001  # 80083938
    .word 0x3c03800a  # 8008393c
    .word 0x8c63cff4  # 80083940
    .word 0x00a22825  # 80083944
    .word 0xac650000  # 80083948
    .word 0x3c03800a  # 8008394c
    .word 0x8c63cfb4  # 80083950
    .word 0x00000000  # 80083954
    .word 0x90620000  # 80083958
    .word 0x00000000  # 8008395c
    .word 0x30420040  # 80083960
    .word 0x14400006  # 80083964
    .word 0x27bdfff8  # 80083968
    .word 0x90620000  # 8008396c
    .word 0x00000000  # 80083970
    .word 0x30420040  # 80083974
    .word 0x1040fffc  # 80083978
    .word 0x00000000  # 8008397c
    .word 0x3c031140  # 80083980
    .word 0x3c02800a  # 80083984
    .word 0x8c42cff8  # 80083988
    .word 0x34630100  # 8008398c
    .word 0xac430000  # 80083990
    .word 0x3c02800a  # 80083994
    .word 0x8c42cff8  # 80083998
    .word 0x00000000  # 8008399c
    .word 0x8c420000  # 800839a0
    .word 0x00000000  # 800839a4
    .word 0xafa20000  # 800839a8
    .word 0x00001021  # 800839ac
    .word 0x27bd0008  # 800839b0
    .word 0x03e00008  # 800839b4
    .word 0x00000000  # 800839b8
