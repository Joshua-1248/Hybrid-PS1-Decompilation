.set noreorder
.set noat

.section .text.libapi_card_status,"ax",@progbits
.balign 4

.globl _card_status
_card_status:
    .word 0x240a00b0  # 80085690
    .word 0x01400008  # 80085694
    .word 0x2409005c  # 80085698
    .word 0x00000000  # 8008569c
