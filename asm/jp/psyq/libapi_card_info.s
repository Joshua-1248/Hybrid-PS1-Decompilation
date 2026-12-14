.set noreorder
.set noat

.section .text.libapi_card_info,"ax",@progbits
.balign 4

.globl _card_info
_card_info:
    .word 0x240a00a0  # 80085670
    .word 0x01400008  # 80085674
    .word 0x240900ab  # 80085678
    .word 0x00000000  # 8008567c
