.set noreorder
.set noat

.section .text.libapi_card_write,"ax",@progbits
.balign 4

.globl _card_write
_card_write:
    .word 0x240a00b0  # 800856e8
    .word 0x01400008  # 800856ec
    .word 0x2409004e  # 800856f0
    .word 0x00000000  # 800856f4
