.set noreorder
.set noat

.section .text.libcd_iso_cmp,"ax",@progbits
.balign 4

.globl libcd_iso_cmp
libcd_iso_cmp:
    .word 0x27bdffe8  # 80083d7c
    .word 0xafbf0010  # 80083d80
    .word 0x0c02134a  # 80083d84
    .word 0x2406000c  # 80083d88
    .word 0x8fbf0010  # 80083d8c
    .word 0x2c420001  # 80083d90
    .word 0x03e00008  # 80083d94
    .word 0x27bd0018  # 80083d98
