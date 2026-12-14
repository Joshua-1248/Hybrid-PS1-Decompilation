.set noreorder
.set noat

.section .text.auto_leaf_80081b5c,"ax",@progbits
.balign 4

.globl CdMode
CdMode:
    .word 0x3c02800a  # 80081b5c
    .word 0x9042cd0c  # 80081b60
    .word 0x03e00008  # 80081b64
    .word 0x00000000  # 80081b68
