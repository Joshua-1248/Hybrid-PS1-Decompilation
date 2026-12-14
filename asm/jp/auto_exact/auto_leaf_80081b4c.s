.set noreorder
.set noat

.section .text.auto_leaf_80081b4c,"ax",@progbits
.balign 4

.globl CdStatus
CdStatus:
    .word 0x3c02800a  # 80081b4c
    .word 0x9042ccfc  # 80081b50
    .word 0x03e00008  # 80081b54
    .word 0x00000000  # 80081b58
