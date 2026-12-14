.set noreorder
.set noat

.section .text.setdrawtpage,"ax",@progbits
.balign 4

.globl SetDrawTPage
SetDrawTPage:
    .word 0x24020001  # 8006f520
    .word 0xa0820003  # 8006f524
    .word 0x10c00002  # 8006f528
    .word 0x3c03e100  # 8006f52c
    .word 0x34630200  # 8006f530
    .word 0x10a00002  # 8006f534
    .word 0x30e209ff  # 8006f538
    .word 0x34420400  # 8006f53c
    .word 0x00621025  # 8006f540
    .word 0x03e00008  # 8006f544
    .word 0xac820004  # 8006f548
