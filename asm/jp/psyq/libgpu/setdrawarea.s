.set noreorder
.set noat

.section .text.setdrawarea,"ax",@progbits
.balign 4

.globl SetDrawArea
SetDrawArea:
    .word 0x27bdffe0  # 80070ae8
    .word 0xafb10014  # 80070aec
    .word 0x00808821  # 80070af0
    .word 0xafb00010  # 80070af4
    .word 0x00a08021  # 80070af8
    .word 0x24020002  # 80070afc
    .word 0xafbf0018  # 80070b00
    .word 0xa2220003  # 80070b04
    .word 0x86040000  # 80070b08
    .word 0x86050002  # 80070b0c
    .word 0x0c01c44d  # 80070b10
    .word 0x00000000  # 80070b14
    .word 0xae220004  # 80070b18
    .word 0x96040000  # 80070b1c
    .word 0x96020004  # 80070b20
    .word 0x96050002  # 80070b24
    .word 0x00822021  # 80070b28
    .word 0x2484ffff  # 80070b2c
    .word 0x00042400  # 80070b30
    .word 0x96020006  # 80070b34
    .word 0x00042403  # 80070b38
    .word 0x00a22821  # 80070b3c
    .word 0x24a5ffff  # 80070b40
    .word 0x00052c00  # 80070b44
    .word 0x0c01c480  # 80070b48
    .word 0x00052c03  # 80070b4c
    .word 0xae220008  # 80070b50
    .word 0x8fbf0018  # 80070b54
    .word 0x8fb10014  # 80070b58
    .word 0x8fb00010  # 80070b5c
    .word 0x27bd0020  # 80070b60
    .word 0x03e00008  # 80070b64
    .word 0x00000000  # 80070b68
