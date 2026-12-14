.set noreorder
.set noat

.section .text.libapi_card_wait,"ax",@progbits
.balign 4

.globl _card_wait
_card_wait:
    .word 0x240a00b0  # 800856a0
    .word 0x01400008  # 800856a4
    .word 0x2409005d  # 800856a8
    .word 0x00000000  # 800856ac
