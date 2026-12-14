.set noreorder
.set noat

.section .text.SpuFree,"ax",@progbits
.balign 4

.globl SpuFree
SpuFree:
    .word 0x27bdffe0  # 80080ac0
    .word 0x3c03800a  # 80080ac4
    .word 0x8c63c760  # 80080ac8
    .word 0x00003021  # 80080acc
    .word 0x18600014  # 80080ad0
    .word 0xafbf0018  # 80080ad4
    .word 0x3c094000  # 80080ad8
    .word 0x3c028000  # 80080adc
    .word 0x00824025  # 80080ae0
    .word 0x00603821  # 80080ae4
    .word 0x3c05800a  # 80080ae8
    .word 0x8ca5c768  # 80080aec
    .word 0x00000000  # 80080af0
    .word 0x8ca30000  # 80080af4
    .word 0x00000000  # 80080af8
    .word 0x00691024  # 80080afc
    .word 0x14400008  # 80080b00
    .word 0x00000000  # 80080b04
    .word 0x14640003  # 80080b08
    .word 0x24c60001  # 80080b0c
    .word 0x080202c9  # 80080b10
    .word 0xaca80000  # 80080b14
    .word 0x00c7102a  # 80080b18
    .word 0x1440fff4  # 80080b1c
    .word 0x24a50008  # 80080b20
    .word 0x0c0202cf  # 80080b24
    .word 0x00000000  # 80080b28
    .word 0x8fbf0018  # 80080b2c
    .word 0x27bd0020  # 80080b30
    .word 0x03e00008  # 80080b34
    .word 0x00000000  # 80080b38
