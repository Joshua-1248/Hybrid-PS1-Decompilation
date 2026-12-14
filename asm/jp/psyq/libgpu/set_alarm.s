.set noreorder
.set noat

.section .text.set_alarm,"ax",@progbits
.balign 4

.globl set_alarm
set_alarm:
    .word 0x27bdffe8  # 800725fc
    .word 0xafbf0010  # 80072600
    .word 0x0c01b547  # 80072604
    .word 0x2404ffff  # 80072608
    .word 0x244200f0  # 8007260c
    .word 0x3c01800a  # 80072610
    .word 0xac22c288  # 80072614
    .word 0x3c01800a  # 80072618
    .word 0xac20c28c  # 8007261c
    .word 0x8fbf0010  # 80072620
    .word 0x27bd0018  # 80072624
    .word 0x03e00008  # 80072628
    .word 0x00000000  # 8007262c
