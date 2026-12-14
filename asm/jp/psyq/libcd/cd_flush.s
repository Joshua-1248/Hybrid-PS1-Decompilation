.set noreorder
.set noat

.section .text.cd_flush,"ax",@progbits
.balign 4

.globl CD_flush
CD_flush:
    .word 0x3c03800a  # 80083250
    .word 0x8c63cfb4  # 80083254
    .word 0x24020001  # 80083258
    .word 0xa0620000  # 8008325c
    .word 0x3c02800a  # 80083260
    .word 0x8c42cfc0  # 80083264
    .word 0x00000000  # 80083268
    .word 0x90420000  # 8008326c
    .word 0x00000000  # 80083270
    .word 0x30420007  # 80083274
    .word 0x10400016  # 80083278
    .word 0x24040001  # 8008327c
    .word 0x24030007  # 80083280
    .word 0x3c02800a  # 80083284
    .word 0x8c42cfb4  # 80083288
    .word 0x00000000  # 8008328c
    .word 0xa0440000  # 80083290
    .word 0x3c02800a  # 80083294
    .word 0x8c42cfc0  # 80083298
    .word 0x00000000  # 8008329c
    .word 0xa0430000  # 800832a0
    .word 0x3c02800a  # 800832a4
    .word 0x8c42cfbc  # 800832a8
    .word 0x00000000  # 800832ac
    .word 0xa0430000  # 800832b0
    .word 0x3c02800a  # 800832b4
    .word 0x8c42cfc0  # 800832b8
    .word 0x00000000  # 800832bc
    .word 0x90420000  # 800832c0
    .word 0x00000000  # 800832c4
    .word 0x30420007  # 800832c8
    .word 0x1440ffed  # 800832cc
    .word 0x00000000  # 800832d0
    .word 0x3c01800a  # 800832d4
    .word 0xa020cfce  # 800832d8
    .word 0x3c02800a  # 800832dc
    .word 0x9042cfce  # 800832e0
    .word 0x3c04800a  # 800832e4
    .word 0x8c84cfb4  # 800832e8
    .word 0x3c03800a  # 800832ec
    .word 0x2463cfcc  # 800832f0
    .word 0x3c01800a  # 800832f4
    .word 0xa022cfcd  # 800832f8
    .word 0x24020002  # 800832fc
    .word 0xa0620000  # 80083300
    .word 0xa0800000  # 80083304
    .word 0x3c02800a  # 80083308
    .word 0x8c42cfc0  # 8008330c
    .word 0x00000000  # 80083310
    .word 0xa0400000  # 80083314
    .word 0x3c03800a  # 80083318
    .word 0x8c63cfc4  # 8008331c
    .word 0x24021325  # 80083320
    .word 0xac620000  # 80083324
    .word 0x03e00008  # 80083328
    .word 0x00000000  # 8008332c
