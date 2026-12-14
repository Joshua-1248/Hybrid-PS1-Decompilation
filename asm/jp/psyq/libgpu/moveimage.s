.set noreorder
.set noat

.section .text.moveimage,"ax",@progbits
.balign 4

.globl MoveImage
MoveImage:
    .word 0x27bdffe0  # 8007005c
    .word 0xafb00010  # 80070060
    .word 0x00808021  # 80070064
    .word 0xafb20018  # 80070068
    .word 0x00a09021  # 8007006c
    .word 0xafb10014  # 80070070
    .word 0x00c08821  # 80070074
    .word 0x3c048001  # 80070078
    .word 0x24845ca8  # 8007007c
    .word 0xafbf001c  # 80070080
    .word 0x0c01bf4f  # 80070084
    .word 0x02002821  # 80070088
    .word 0x86020004  # 8007008c
    .word 0x00000000  # 80070090
    .word 0x1040001b  # 80070094
    .word 0x2402ffff  # 80070098
    .word 0x86020006  # 8007009c
    .word 0x00000000  # 800700a0
    .word 0x14400003  # 800700a4
    .word 0x00111400  # 800700a8
    .word 0x0801c041  # 800700ac
    .word 0x2402ffff  # 800700b0
    .word 0x3243ffff  # 800700b4
    .word 0x00431025  # 800700b8
    .word 0x3c05800a  # 800700bc
    .word 0x24a5c220  # 800700c0
    .word 0x8e040000  # 800700c4
    .word 0x3c03800a  # 800700c8
    .word 0x8c63c168  # 800700cc
    .word 0x24060014  # 800700d0
    .word 0x3c01800a  # 800700d4
    .word 0xac22c224  # 800700d8
    .word 0xaca40000  # 800700dc
    .word 0x8e020004  # 800700e0
    .word 0x00003821  # 800700e4
    .word 0x3c01800a  # 800700e8
    .word 0xac22c228  # 800700ec
    .word 0x8c640018  # 800700f0
    .word 0x8c620008  # 800700f4
    .word 0x00000000  # 800700f8
    .word 0x0040f809  # 800700fc
    .word 0x24a5fff8  # 80070100
    .word 0x8fbf001c  # 80070104
    .word 0x8fb20018  # 80070108
    .word 0x8fb10014  # 8007010c
    .word 0x8fb00010  # 80070110
    .word 0x27bd0020  # 80070114
    .word 0x03e00008  # 80070118
    .word 0x00000000  # 8007011c
