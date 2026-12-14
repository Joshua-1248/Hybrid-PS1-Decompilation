.set noreorder
.set noat

.section .text.get_mode,"ax",@progbits
.balign 4

.globl get_mode
get_mode:
    .word 0x3c02800a  # 800710dc
    .word 0x9042c170  # 800710e0
    .word 0x00000000  # 800710e4
    .word 0x2442ffff  # 800710e8
    .word 0x2c420002  # 800710ec
    .word 0x10400008  # 800710f0
    .word 0x00000000  # 800710f4
    .word 0x10a00002  # 800710f8
    .word 0x3c03e100  # 800710fc
    .word 0x34630800  # 80071100
    .word 0x10800009  # 80071104
    .word 0x30c227ff  # 80071108
    .word 0x0801c44b  # 8007110c
    .word 0x34421000  # 80071110
    .word 0x10a00002  # 80071114
    .word 0x3c03e100  # 80071118
    .word 0x34630200  # 8007111c
    .word 0x10800002  # 80071120
    .word 0x30c209ff  # 80071124
    .word 0x34420400  # 80071128
    .word 0x03e00008  # 8007112c
    .word 0x00621025  # 80071130
