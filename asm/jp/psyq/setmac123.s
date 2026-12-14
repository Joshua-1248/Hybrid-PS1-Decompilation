.set noreorder
.set noat

.section .text.setmac123,"ax",@progbits
.balign 4

.globl SetMAC123
SetMAC123:
    .word 0x4884c800  # 8006e824
    .word 0x4885d000  # 8006e828
    .word 0x4886d800  # 8006e82c
    .word 0x03e00008  # 8006e830
    .word 0x00000000  # 8006e834
