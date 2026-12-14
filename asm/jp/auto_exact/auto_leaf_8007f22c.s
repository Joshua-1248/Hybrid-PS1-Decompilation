.set noreorder
.set noat

.section .text._SsVmKeyOffNow,"ax",@progbits
.balign 4

.globl _SsVmKeyOffNow
_SsVmKeyOffNow:
    .word 0x3c048010  # 8007f22c
    .word 0x94841a72  # 8007f230
    .word 0x00000000  # 8007f234
    .word 0x3083ffff  # 8007f238
    .word 0x2c620010  # 8007f23c
    .word 0x10400004  # 8007f240
    .word 0x24020001  # 8007f244
    .word 0x00623004  # 8007f248
    .word 0x0801fc99  # 8007f24c
    .word 0x00002821  # 8007f250
    .word 0x00003021  # 8007f254
    .word 0x2463fff0  # 8007f258
    .word 0x00622804  # 8007f25c
    .word 0x3083ffff  # 8007f260
    .word 0x00031040  # 8007f264
    .word 0x00431021  # 8007f268
    .word 0x00021080  # 8007f26c
    .word 0x00431021  # 8007f270
    .word 0x00021080  # 8007f274
    .word 0x3c01800f  # 8007f278
    .word 0x00220821  # 8007f27c
    .word 0xa020afa3  # 8007f280
    .word 0x3c038017  # 8007f284
    .word 0x94636498  # 8007f288
    .word 0x3c048017  # 8007f28c
    .word 0x9484649a  # 8007f290
    .word 0x3c01800f  # 8007f294
    .word 0x00220821  # 8007f298
    .word 0xa420af8c  # 8007f29c
    .word 0x3c01800f  # 8007f2a0
    .word 0x00220821  # 8007f2a4
    .word 0xa420af88  # 8007f2a8
    .word 0x3c02800e  # 8007f2ac
    .word 0x9442a570  # 8007f2b0
    .word 0x00661825  # 8007f2b4
    .word 0x3c018017  # 8007f2b8
    .word 0xa4236498  # 8007f2bc
    .word 0x00031827  # 8007f2c0
    .word 0x00431024  # 8007f2c4
    .word 0x3c01800e  # 8007f2c8
    .word 0xa422a570  # 8007f2cc
    .word 0x3c02800e  # 8007f2d0
    .word 0x9442a572  # 8007f2d4
    .word 0x00852025  # 8007f2d8
    .word 0x3c018017  # 8007f2dc
    .word 0xa424649a  # 8007f2e0
    .word 0x00042027  # 8007f2e4
    .word 0x00441024  # 8007f2e8
    .word 0x3c01800e  # 8007f2ec
    .word 0xa422a572  # 8007f2f0
    .word 0x03e00008  # 8007f2f4
    .word 0x00000000  # 8007f2f8
