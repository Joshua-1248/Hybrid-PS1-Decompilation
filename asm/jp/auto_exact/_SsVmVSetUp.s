.set noreorder
.set noat

.section .text._SsVmVSetUp,"ax",@progbits
.balign 4

.globl _SsVmVSetUp
_SsVmVSetUp:
    .word 0x00803821  # 80080924
    .word 0x3082ffff  # 80080928
    .word 0x2c420010  # 8008092c
    .word 0x10400010  # 80080930
    .word 0x00a04021  # 80080934
    .word 0x00041400  # 80080938
    .word 0x00022403  # 8008093c
    .word 0x3c018010  # 80080940
    .word 0x00240821  # 80080944
    .word 0x90231a78  # 80080948
    .word 0x24020001  # 8008094c
    .word 0x14620023  # 80080950
    .word 0x2402ffff  # 80080954
    .word 0x00051c00  # 80080958
    .word 0x3c02800f  # 8008095c
    .word 0x84427dac  # 80080960
    .word 0x00031c03  # 80080964
    .word 0x0062102a  # 80080968
    .word 0x14400003  # 8008096c
    .word 0x00041080  # 80080970
    .word 0x08020278  # 80080974
    .word 0x2402ffff  # 80080978
    .word 0x3c01800f  # 8008097c
    .word 0x00220821  # 80080980
    .word 0x8c25d160  # 80080984
    .word 0x3c01800f  # 80080988
    .word 0x00220821  # 8008098c
    .word 0x8c24d120  # 80080990
    .word 0x3c01800f  # 80080994
    .word 0x00220821  # 80080998
    .word 0x8c26d228  # 8008099c
    .word 0x00031100  # 800809a0
    .word 0x3c018010  # 800809a4
    .word 0xa0271a59  # 800809a8
    .word 0x3c018010  # 800809ac
    .word 0xa0281a5e  # 800809b0
    .word 0x00441021  # 800809b4
    .word 0x8c430008  # 800809b8
    .word 0x00001021  # 800809bc
    .word 0x3c018010  # 800809c0
    .word 0xac258dbc  # 800809c4
    .word 0x3c01800f  # 800809c8
    .word 0xac247db4  # 800809cc
    .word 0x3c018010  # 800809d0
    .word 0xac268fd4  # 800809d4
    .word 0x3c018010  # 800809d8
    .word 0xa0231a5f  # 800809dc
    .word 0x03e00008  # 800809e0
    .word 0x00000000  # 800809e4
