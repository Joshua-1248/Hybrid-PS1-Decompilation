.set noreorder
.set noat

.section .text.putdrawenv,"ax",@progbits
.balign 4

.globl PutDrawEnv
PutDrawEnv:
    .word 0x27bdffe0  # 80070344
    .word 0xafb20018  # 80070348
    .word 0x3c12800a  # 8007034c
    .word 0x2652c172  # 80070350
    .word 0xafbf001c  # 80070354
    .word 0xafb10014  # 80070358
    .word 0xafb00010  # 8007035c
    .word 0x92420000  # 80070360
    .word 0x00000000  # 80070364
    .word 0x2c420002  # 80070368
    .word 0x14400008  # 8007036c
    .word 0x00808821  # 80070370
    .word 0x3c048001  # 80070374
    .word 0x24845cf8  # 80070378
    .word 0x3c02800a  # 8007037c
    .word 0x8c42c16c  # 80070380
    .word 0x00000000  # 80070384
    .word 0x0040f809  # 80070388
    .word 0x02202821  # 8007038c
    .word 0x2630001c  # 80070390
    .word 0x02002021  # 80070394
    .word 0x0c01c393  # 80070398
    .word 0x02202821  # 8007039c
    .word 0x3c0400ff  # 800703a0
    .word 0x3484ffff  # 800703a4
    .word 0x02002821  # 800703a8
    .word 0x24060040  # 800703ac
    .word 0x8e22001c  # 800703b0
    .word 0x3c03800a  # 800703b4
    .word 0x8c63c168  # 800703b8
    .word 0x00441025  # 800703bc
    .word 0xae22001c  # 800703c0
    .word 0x8c640018  # 800703c4
    .word 0x8c620008  # 800703c8
    .word 0x00000000  # 800703cc
    .word 0x0040f809  # 800703d0
    .word 0x00003821  # 800703d4
    .word 0x2647000e  # 800703d8
    .word 0x02203021  # 800703dc
    .word 0x26280050  # 800703e0
    .word 0x8cc20000  # 800703e4
    .word 0x8cc30004  # 800703e8
    .word 0x8cc40008  # 800703ec
    .word 0x8cc5000c  # 800703f0
    .word 0xace20000  # 800703f4
    .word 0xace30004  # 800703f8
    .word 0xace40008  # 800703fc
    .word 0xace5000c  # 80070400
    .word 0x24c60010  # 80070404
    .word 0x14c8fff6  # 80070408
    .word 0x24e70010  # 8007040c
    .word 0x8cc20000  # 80070410
    .word 0x8cc30004  # 80070414
    .word 0x8cc40008  # 80070418
    .word 0xace20000  # 8007041c
    .word 0xace30004  # 80070420
    .word 0xace40008  # 80070424
    .word 0x02201021  # 80070428
    .word 0x8fbf001c  # 8007042c
    .word 0x8fb20018  # 80070430
    .word 0x8fb10014  # 80070434
    .word 0x8fb00010  # 80070438
    .word 0x27bd0020  # 8007043c
    .word 0x03e00008  # 80070440
    .word 0x00000000  # 80070444
