.set noreorder
.set noat

.section .text.send_pad,"ax",@progbits
.balign 4

.globl _send_pad
_send_pad:
    .word 0x3c01800a  # 8006d37c
    .word 0xac3fe6e4  # 8006d380
    .word 0x0c01b264  # 8006d384
    .word 0x00000000  # 8006d388
    .word 0x240a00b0  # 8006d38c
    .word 0x0140f809  # 8006d390
    .word 0x24090057  # 8006d394
    .word 0x8c42016c  # 8006d398
    .word 0x3c0a8007  # 8006d39c
    .word 0x3c098007  # 8006d3a0
    .word 0x3c01800a  # 8006d3a4
    .word 0x204307a0  # 8006d3a8
    .word 0x254ad3f8  # 8006d3ac
    .word 0x2529d408  # 8006d3b0
    .word 0xac23e6e8  # 8006d3b4
    .word 0x8d430000  # 8006d3b8
    .word 0x254a0004  # 8006d3bc
    .word 0xac4303d8  # 8006d3c0
    .word 0x24420004  # 8006d3c4
    .word 0x1549fffb  # 8006d3c8
    .word 0xac4304dc  # 8006d3cc
    .word 0x0c01b4d1  # 8006d3d0
    .word 0x00000000  # 8006d3d4
    .word 0x0c01b268  # 8006d3d8
    .word 0x00000000  # 8006d3dc
    .word 0x3c1f800a  # 8006d3e0
    .word 0x8fffe6e4  # 8006d3e4
    .word 0x3c02800a  # 8006d3e8
    .word 0x8c42e6e8  # 8006d3ec
    .word 0x03e00008  # 8006d3f0
    .word 0x00000000  # 8006d3f4
