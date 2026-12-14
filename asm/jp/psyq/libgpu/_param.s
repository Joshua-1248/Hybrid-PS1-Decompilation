.set noreorder
.set noat

.section .text._param,"ax",@progbits
.balign 4

.globl _param
_param:
    .word 0x3c021000  # 80071d38
    .word 0x3c03800a  # 80071d3c
    .word 0x8c63c244  # 80071d40
    .word 0x00822025  # 80071d44
    .word 0xac640000  # 80071d48
    .word 0x3c02800a  # 80071d4c
    .word 0x8c42c240  # 80071d50
    .word 0x3c0300ff  # 80071d54
    .word 0x8c420000  # 80071d58
    .word 0x3463ffff  # 80071d5c
    .word 0x03e00008  # 80071d60
    .word 0x00431024  # 80071d64
