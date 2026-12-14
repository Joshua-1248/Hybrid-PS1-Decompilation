.set noreorder
.set noat

.section .text.CdReadMode,"ax",@progbits
.balign 4

.globl CdReadMode
CdReadMode:
    .word 0x3c03800a  # 80084ca0
    .word 0x2463d038  # 80084ca4
    .word 0x8c620000  # 80084ca8
    .word 0xac640000  # 80084cac
    .word 0x03e00008  # 80084cb0
    .word 0x00000000  # 80084cb4
