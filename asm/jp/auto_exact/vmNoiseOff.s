.set noreorder
.set noat

.section .text.vmNoiseOff,"ax",@progbits
.balign 4

.globl vmNoiseOff
vmNoiseOff:
    .word 0x308400ff  # 8007f1e8
    .word 0x00041040  # 8007f1ec
    .word 0x00441021  # 8007f1f0
    .word 0x00021080  # 8007f1f4
    .word 0x00441021  # 8007f1f8
    .word 0x00021080  # 8007f1fc
    .word 0x3c01800f  # 8007f200
    .word 0x00220821  # 8007f204
    .word 0xa020afa3  # 8007f208
    .word 0x3c03800a  # 8007f20c
    .word 0x8c63cadc  # 8007f210
    .word 0x3c01800f  # 8007f214
    .word 0x00220821  # 8007f218
    .word 0xa420af8c  # 8007f21c
    .word 0xa4600194  # 8007f220
    .word 0x03e00008  # 8007f224
    .word 0xa4600196  # 8007f228
