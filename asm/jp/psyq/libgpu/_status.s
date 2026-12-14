.set noreorder
.set noat

.section .text._status,"ax",@progbits
.balign 4

.globl _status
_status:
    .word 0x3c02800a  # 80071444
    .word 0x8c42c244  # 80071448
    .word 0x00000000  # 8007144c
    .word 0x8c420000  # 80071450
    .word 0x03e00008  # 80071454
    .word 0x00000000  # 80071458
