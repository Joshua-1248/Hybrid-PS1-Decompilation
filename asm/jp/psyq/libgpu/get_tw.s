.set noreorder
.set noat

.section .text.get_tw,"ax",@progbits
.balign 4

.globl get_tw
get_tw:
    .word 0x14800003  # 80071310
    .word 0x27bdfff0  # 80071314
    .word 0x0801c4e2  # 80071318
    .word 0x00001021  # 8007131c
    .word 0x90850000  # 80071320
    .word 0x00000000  # 80071324
    .word 0x000528c2  # 80071328
    .word 0xafa50000  # 8007132c
    .word 0x84860004  # 80071330
    .word 0x00000000  # 80071334
    .word 0x00063023  # 80071338
    .word 0x30c600ff  # 8007133c
    .word 0x000630c3  # 80071340
    .word 0xafa60008  # 80071344
    .word 0x90820002  # 80071348
    .word 0x00052a80  # 8007134c
    .word 0x000210c2  # 80071350
    .word 0xafa20004  # 80071354
    .word 0x000213c0  # 80071358
    .word 0x84830006  # 8007135c
    .word 0x3c04e200  # 80071360
    .word 0x00a42825  # 80071364
    .word 0x00451025  # 80071368
    .word 0x00031823  # 8007136c
    .word 0x306300ff  # 80071370
    .word 0x000318c3  # 80071374
    .word 0x00032140  # 80071378
    .word 0x00441025  # 8007137c
    .word 0x00461025  # 80071380
    .word 0xafa3000c  # 80071384
    .word 0x27bd0010  # 80071388
    .word 0x03e00008  # 8007138c
    .word 0x00000000  # 80071390
