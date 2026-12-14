.set noreorder
.set noat

.section .text.setdefdrawenv,"ax",@progbits
.balign 4

.globl SetDefDrawEnv
SetDefDrawEnv:
    .word 0x27bdffd8  # 8006f028
    .word 0xafb20018  # 8006f02c
    .word 0x8fb20038  # 8006f030
    .word 0xafb10014  # 8006f034
    .word 0x00808821  # 8006f038
    .word 0xafb3001c  # 8006f03c
    .word 0x00a09821  # 8006f040
    .word 0xafb40020  # 8006f044
    .word 0x00c0a021  # 8006f048
    .word 0xafb00010  # 8006f04c
    .word 0xafbf0024  # 8006f050
    .word 0x0c01b88e  # 8006f054
    .word 0x00e08021  # 8006f058
    .word 0x24030001  # 8006f05c
    .word 0xa6330000  # 8006f060
    .word 0xa6340002  # 8006f064
    .word 0xa6300004  # 8006f068
    .word 0xa620000c  # 8006f06c
    .word 0xa620000e  # 8006f070
    .word 0xa6200010  # 8006f074
    .word 0xa6200012  # 8006f078
    .word 0xa2200019  # 8006f07c
    .word 0xa220001a  # 8006f080
    .word 0xa220001b  # 8006f084
    .word 0xa2230016  # 8006f088
    .word 0x10400003  # 8006f08c
    .word 0xa6320006  # 8006f090
    .word 0x0801bc28  # 8006f094
    .word 0x2a420121  # 8006f098
    .word 0x2a420101  # 8006f09c
    .word 0xa2220017  # 8006f0a0
    .word 0x02201021  # 8006f0a4
    .word 0x2403000a  # 8006f0a8
    .word 0xa4530008  # 8006f0ac
    .word 0xa454000a  # 8006f0b0
    .word 0xa4430014  # 8006f0b4
    .word 0xa0400018  # 8006f0b8
    .word 0x8fbf0024  # 8006f0bc
    .word 0x8fb40020  # 8006f0c0
    .word 0x8fb3001c  # 8006f0c4
    .word 0x8fb20018  # 8006f0c8
    .word 0x8fb10014  # 8006f0cc
    .word 0x8fb00010  # 8006f0d0
    .word 0x27bd0028  # 8006f0d4
    .word 0x03e00008  # 8006f0d8
    .word 0x00000000  # 8006f0dc
