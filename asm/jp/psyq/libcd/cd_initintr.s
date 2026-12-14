.set noreorder
.set noat

.section .text.cd_initintr,"ax",@progbits
.balign 4

.globl CD_initintr
CD_initintr:
    .word 0x27bdffe8  # 80083424
    .word 0xafbf0010  # 80083428
    .word 0x3c01800a  # 8008342c
    .word 0xac20ccf0  # 80083430
    .word 0x3c01800a  # 80083434
    .word 0xac20ccec  # 80083438
    .word 0x3c01800a  # 8008343c
    .word 0xac20cd00  # 80083440
    .word 0x3c01800a  # 80083444
    .word 0xac20ccfc  # 80083448
    .word 0x0c01b5c4  # 8008344c
    .word 0x00000000  # 80083450
    .word 0x3c058008  # 80083454
    .word 0x24a539cc  # 80083458
    .word 0x0c01b5d0  # 8008345c
    .word 0x24040002  # 80083460
    .word 0x8fbf0010  # 80083464
    .word 0x27bd0018  # 80083468
    .word 0x03e00008  # 8008346c
    .word 0x00000000  # 80083470
