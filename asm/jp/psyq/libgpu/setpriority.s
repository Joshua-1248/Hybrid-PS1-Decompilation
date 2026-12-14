.set noreorder
.set noat

.section .text.setpriority,"ax",@progbits
.balign 4

.globl SetPriority
SetPriority:
    .word 0x24020002  # 80070bb0
    .word 0xa0820003  # 80070bb4
    .word 0x10a00002  # 80070bb8
    .word 0x3c02e600  # 80070bbc
    .word 0x34420002  # 80070bc0
    .word 0x10c00002  # 80070bc4
    .word 0x00000000  # 80070bc8
    .word 0x34420001  # 80070bcc
    .word 0xac820004  # 80070bd0
    .word 0x03e00008  # 80070bd4
    .word 0xac800008  # 80070bd8
