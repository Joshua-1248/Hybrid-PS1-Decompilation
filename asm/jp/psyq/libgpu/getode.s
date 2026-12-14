.set noreorder
.set noat

.section .text.getode,"ax",@progbits
.balign 4

.globl GetODE
GetODE:
    .word 0x3c02800a  # 80070a7c
    .word 0x8c42c168  # 80070a80
    .word 0x27bdffe8  # 80070a84
    .word 0xafbf0010  # 80070a88
    .word 0x8c420038  # 80070a8c
    .word 0x00000000  # 80070a90
    .word 0x0040f809  # 80070a94
    .word 0x00000000  # 80070a98
    .word 0x8fbf0010  # 80070a9c
    .word 0x000217c2  # 80070aa0
    .word 0x03e00008  # 80070aa4
    .word 0x27bd0018  # 80070aa8
