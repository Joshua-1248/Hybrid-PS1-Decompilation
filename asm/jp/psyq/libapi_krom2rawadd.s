.set noreorder
.set noat

.section .text.libapi_krom2rawadd,"ax",@progbits
.balign 4

.globl Krom2RawAdd
Krom2RawAdd:
    .word 0x240a00b0  # 8006ca50
    .word 0x01400008  # 8006ca54
    .word 0x24090051  # 8006ca58
    .word 0x00000000  # 8006ca5c
