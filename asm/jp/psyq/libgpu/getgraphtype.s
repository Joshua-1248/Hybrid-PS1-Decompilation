.set noreorder
.set noat

.section .text.getgraphtype,"ax",@progbits
.balign 4

.globl GetGraphType
GetGraphType:
    .word 0x3c02800a  # 8006fbb8
    .word 0x9042c170  # 8006fbbc
    .word 0x03e00008  # 8006fbc0
    .word 0x00000000  # 8006fbc4
