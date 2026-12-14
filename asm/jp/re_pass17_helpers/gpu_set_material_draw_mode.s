.set noreorder
.set noat

.section .text.gpu_set_material_draw_mode,"ax",@progbits
.balign 4

.globl gpu_set_material_draw_mode
gpu_set_material_draw_mode:
    .word 0x27bdffe0  # 80047598
    .word 0x00042400  # 8004759c
    .word 0x00042403  # 800475a0
    .word 0x00041080  # 800475a4
    .word 0x00441021  # 800475a8
    .word 0x00021080  # 800475ac
    .word 0xafb00018  # 800475b0
    .word 0x8f901834  # 800475b4
    .word 0x00002821  # 800475b8
    .word 0xafbf001c  # 800475bc
    .word 0x3c018010  # 800475c0
    .word 0x00220821  # 800475c4
    .word 0x94271d98  # 800475c8
    .word 0x24060001  # 800475cc
    .word 0xafa00010  # 800475d0
    .word 0x2602000c  # 800475d4
    .word 0xaf821834  # 800475d8
    .word 0x0c01c2f7  # 800475dc
    .word 0x02002021  # 800475e0
    .word 0x3c0500ff  # 800475e4
    .word 0x34a5ffff  # 800475e8
    .word 0x3c06ff00  # 800475ec
    .word 0x8f841738  # 800475f0
    .word 0x8e030000  # 800475f4
    .word 0x8c820080  # 800475f8
    .word 0x00661824  # 800475fc
    .word 0x00451024  # 80047600
    .word 0x00621825  # 80047604
    .word 0xae030000  # 80047608
    .word 0x8c820080  # 8004760c
    .word 0x02058024  # 80047610
    .word 0x00461024  # 80047614
    .word 0x00501025  # 80047618
    .word 0xac820080  # 8004761c
    .word 0x8fbf001c  # 80047620
    .word 0x8fb00018  # 80047624
    .word 0x27bd0020  # 80047628
    .word 0x03e00008  # 8004762c
    .word 0x00000000  # 80047630
