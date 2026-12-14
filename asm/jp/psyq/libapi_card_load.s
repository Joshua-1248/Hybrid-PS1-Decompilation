.set noreorder
.set noat

.section .text.libapi_card_load,"ax",@progbits
.balign 4

.globl _card_load
_card_load:
    .word 0x240a00a0  # 80085680
    .word 0x01400008  # 80085684
    .word 0x240900ac  # 80085688
    .word 0x00000000  # 8008568c
