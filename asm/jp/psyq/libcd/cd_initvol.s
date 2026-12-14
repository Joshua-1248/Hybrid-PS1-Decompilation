.set noreorder
.set noat

.section .text.cd_initvol,"ax",@progbits
.balign 4

.globl CD_initvol
CD_initvol:
    .word 0x3c03800a  # 80083330
    .word 0x8c63cfc8  # 80083334
    .word 0x00000000  # 80083338
    .word 0x946201b8  # 8008333c
    .word 0x00000000  # 80083340
    .word 0x14400009  # 80083344
    .word 0x27bdfff8  # 80083348
    .word 0x946201ba  # 8008334c
    .word 0x00000000  # 80083350
    .word 0x14400006  # 80083354
    .word 0x24023fff  # 80083358
    .word 0xa4620180  # 8008335c
    .word 0xa4620182  # 80083360
    .word 0x3c03800a  # 80083364
    .word 0x8c63cfc8  # 80083368
    .word 0x24023fff  # 8008336c
    .word 0xa46201b0  # 80083370
    .word 0xa46201b2  # 80083374
    .word 0x3402c001  # 80083378
    .word 0xa46201aa  # 8008337c
    .word 0x3c03800a  # 80083380
    .word 0x8c63cfb4  # 80083384
    .word 0x24020080  # 80083388
    .word 0xa3a20002  # 8008338c
    .word 0xa3a20000  # 80083390
    .word 0x24020002  # 80083394
    .word 0xa3a00003  # 80083398
    .word 0xa3a00001  # 8008339c
    .word 0xa0620000  # 800833a0
    .word 0x3c03800a  # 800833a4
    .word 0x8c63cfbc  # 800833a8
    .word 0x93a20000  # 800833ac
    .word 0x00000000  # 800833b0
    .word 0xa0620000  # 800833b4
    .word 0x3c03800a  # 800833b8
    .word 0x8c63cfc0  # 800833bc
    .word 0x93a20001  # 800833c0
    .word 0x00000000  # 800833c4
    .word 0xa0620000  # 800833c8
    .word 0x3c03800a  # 800833cc
    .word 0x8c63cfb4  # 800833d0
    .word 0x24020003  # 800833d4
    .word 0xa0620000  # 800833d8
    .word 0x3c03800a  # 800833dc
    .word 0x8c63cfb8  # 800833e0
    .word 0x93a20002  # 800833e4
    .word 0x00000000  # 800833e8
    .word 0xa0620000  # 800833ec
    .word 0x3c03800a  # 800833f0
    .word 0x8c63cfbc  # 800833f4
    .word 0x93a20003  # 800833f8
    .word 0x00000000  # 800833fc
    .word 0xa0620000  # 80083400
    .word 0x3c03800a  # 80083404
    .word 0x8c63cfc0  # 80083408
    .word 0x24020020  # 8008340c
    .word 0xa0620000  # 80083410
    .word 0x00001021  # 80083414
    .word 0x27bd0008  # 80083418
    .word 0x03e00008  # 8008341c
    .word 0x00000000  # 80083420
