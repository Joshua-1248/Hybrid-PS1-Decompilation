.set noreorder
.set noat

.section .text.PAD_init,"ax",@progbits
.balign 4

.globl PAD_init
PAD_init:
    .word 0x27bdffd8  # 8006cf54
    .word 0xafb00010  # 8006cf58
    .word 0x00808021  # 8006cf5c
    .word 0xafb10014  # 8006cf60
    .word 0x00a08821  # 8006cf64
    .word 0xafb20018  # 8006cf68
    .word 0x00c09021  # 8006cf6c
    .word 0xafb3001c  # 8006cf70
    .word 0xafbf0020  # 8006cf74
    .word 0x0c01b505  # 8006cf78
    .word 0x00e09821  # 8006cf7c
    .word 0x0c01b264  # 8006cf80
    .word 0x00000000  # 8006cf84
    .word 0x0c01b4b7  # 8006cf88
    .word 0x00000000  # 8006cf8c
    .word 0x0c01b268  # 8006cf90
    .word 0x00000000  # 8006cf94
    .word 0x0c01b298  # 8006cf98
    .word 0x00002021  # 8006cf9c
    .word 0x0c01b43d  # 8006cfa0
    .word 0x00000000  # 8006cfa4
    .word 0x02002021  # 8006cfa8
    .word 0x02202821  # 8006cfac
    .word 0x02403021  # 8006cfb0
    .word 0x0c01b4a1  # 8006cfb4
    .word 0x02603821  # 8006cfb8
    .word 0x0c01b4df  # 8006cfbc
    .word 0x00000000  # 8006cfc0
    .word 0x24020001  # 8006cfc4
    .word 0x3c018009  # 8006cfc8
    .word 0xac226c94  # 8006cfcc
    .word 0x8fbf0020  # 8006cfd0
    .word 0x8fb3001c  # 8006cfd4
    .word 0x8fb20018  # 8006cfd8
    .word 0x8fb10014  # 8006cfdc
    .word 0x8fb00010  # 8006cfe0
    .word 0x27bd0028  # 8006cfe4
    .word 0x03e00008  # 8006cfe8
    .word 0x00000000  # 8006cfec
