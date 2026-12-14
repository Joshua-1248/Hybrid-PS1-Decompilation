.set noreorder
.set noat

.section .text.getdrawenv,"ax",@progbits
.balign 4

.globl GetDrawEnv
GetDrawEnv:
    .word 0x27bdffe8  # 80070564
    .word 0xafb00010  # 80070568
    .word 0x00808021  # 8007056c
    .word 0x3c05800a  # 80070570
    .word 0x24a5c180  # 80070574
    .word 0xafbf0014  # 80070578
    .word 0x0c021356  # 8007057c
    .word 0x2406005c  # 80070580
    .word 0x02001021  # 80070584
    .word 0x8fbf0014  # 80070588
    .word 0x8fb00010  # 8007058c
    .word 0x27bd0018  # 80070590
    .word 0x03e00008  # 80070594
    .word 0x00000000  # 80070598
