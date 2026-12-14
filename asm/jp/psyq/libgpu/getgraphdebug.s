.set noreorder
.set noat

.section .text.getgraphdebug,"ax",@progbits
.balign 4

.globl GetGraphDebug
GetGraphDebug:
    .word 0x3c02800a  # 8006fbc8
    .word 0x9042c172  # 8006fbcc
    .word 0x03e00008  # 8006fbd0
    .word 0x00000000  # 8006fbd4
