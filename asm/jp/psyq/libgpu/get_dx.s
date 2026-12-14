.set noreorder
.set noat

.section .text.get_dx,"ax",@progbits
.balign 4

.globl get_dx
get_dx:
    .word 0x3c03800a  # 80071394
    .word 0x9063c170  # 80071398
    .word 0x24020001  # 8007139c
    .word 0x10620005  # 800713a0
    .word 0x24020002  # 800713a4
    .word 0x1062000d  # 800713a8
    .word 0x00000000  # 800713ac
    .word 0x0801c50e  # 800713b0
    .word 0x00000000  # 800713b4
    .word 0x3c02800a  # 800713b8
    .word 0x9042c173  # 800713bc
    .word 0x00000000  # 800713c0
    .word 0x1040001c  # 800713c4
    .word 0x24020400  # 800713c8
    .word 0x84830004  # 800713cc
    .word 0x84840000  # 800713d0
    .word 0x00431023  # 800713d4
    .word 0x0801c50f  # 800713d8
    .word 0x00441023  # 800713dc
    .word 0x3c02800a  # 800713e0
    .word 0x9042c173  # 800713e4
    .word 0x00000000  # 800713e8
    .word 0x1040000a  # 800713ec
    .word 0x00000000  # 800713f0
    .word 0x94820004  # 800713f4
    .word 0x84840000  # 800713f8
    .word 0x00021400  # 800713fc
    .word 0x00021c03  # 80071400
    .word 0x000217c2  # 80071404
    .word 0x00621821  # 80071408
    .word 0x00031843  # 8007140c
    .word 0x0801c4f5  # 80071410
    .word 0x24020400  # 80071414
    .word 0x94820000  # 80071418
    .word 0x00000000  # 8007141c
    .word 0x00021400  # 80071420
    .word 0x00021c03  # 80071424
    .word 0x000217c2  # 80071428
    .word 0x00621821  # 8007142c
    .word 0x0801c50f  # 80071430
    .word 0x00031043  # 80071434
    .word 0x84820000  # 80071438
    .word 0x03e00008  # 8007143c
    .word 0x00000000  # 80071440
