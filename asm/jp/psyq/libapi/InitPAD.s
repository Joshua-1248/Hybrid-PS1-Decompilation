.set noreorder
.set noat

.section .text.InitPAD,"ax",@progbits
.balign 4

.globl InitPAD
InitPAD:
    .word 0x27bdffd8  # 8006cff0
    .word 0xafb00010  # 8006cff4
    .word 0x00808021  # 8006cff8
    .word 0xafb10014  # 8006cffc
    .word 0x00a08821  # 8006d000
    .word 0xafb20018  # 8006d004
    .word 0x00c09021  # 8006d008
    .word 0xafb3001c  # 8006d00c
    .word 0xafbf0020  # 8006d010
    .word 0x0c01b505  # 8006d014
    .word 0x00e09821  # 8006d018
    .word 0x0c01b264  # 8006d01c
    .word 0x00000000  # 8006d020
    .word 0x0c01b4b7  # 8006d024
    .word 0x00000000  # 8006d028
    .word 0x0c01b268  # 8006d02c
    .word 0x00000000  # 8006d030
    .word 0x0c01b298  # 8006d034
    .word 0x00002021  # 8006d038
    .word 0x0c01b43d  # 8006d03c
    .word 0x00000000  # 8006d040
    .word 0x02002021  # 8006d044
    .word 0x02202821  # 8006d048
    .word 0x02403021  # 8006d04c
    .word 0x0c01b495  # 8006d050
    .word 0x02603821  # 8006d054
    .word 0x0c01b4df  # 8006d058
    .word 0x00000000  # 8006d05c
    .word 0x24020001  # 8006d060
    .word 0x3c018009  # 8006d064
    .word 0xac226c94  # 8006d068
    .word 0x8fbf0020  # 8006d06c
    .word 0x8fb3001c  # 8006d070
    .word 0x8fb20018  # 8006d074
    .word 0x8fb10014  # 8006d078
    .word 0x8fb00010  # 8006d07c
    .word 0x27bd0028  # 8006d080
    .word 0x03e00008  # 8006d084
    .word 0x00000000  # 8006d088
