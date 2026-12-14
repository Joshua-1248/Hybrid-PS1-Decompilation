.set noreorder
.set noat

.section .text.SpuWritePartly,"ax",@progbits
.balign 4

.globl SpuWritePartly
SpuWritePartly:
    .word 0x27bdffe8  # 80081638
    .word 0xafb00010  # 8008163c
    .word 0x00a08021  # 80081640
    .word 0x3c020007  # 80081644
    .word 0x3442eff0  # 80081648
    .word 0x0050102b  # 8008164c
    .word 0x10400003  # 80081650
    .word 0xafbf0014  # 80081654
    .word 0x3c100007  # 80081658
    .word 0x3610eff0  # 8008165c
    .word 0x0c01d2a2  # 80081660
    .word 0x02002821  # 80081664
    .word 0x3c02800a  # 80081668
    .word 0x8c42c2c8  # 8008166c
    .word 0x00000000  # 80081670
    .word 0x14400003  # 80081674
    .word 0x02001021  # 80081678
    .word 0x3c01800a  # 8008167c
    .word 0xac20c2c4  # 80081680
    .word 0x8fbf0014  # 80081684
    .word 0x8fb00010  # 80081688
    .word 0x27bd0018  # 8008168c
    .word 0x03e00008  # 80081690
    .word 0x00000000  # 80081694
