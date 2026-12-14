.set noreorder
.set noat

.section .text.libapi_new_card,"ax",@progbits
.balign 4

.globl _new_card
_new_card:
    .word 0x240a00b0  # 800856f8
    .word 0x01400008  # 800856fc
    .word 0x24090050  # 80085700
    .word 0x00000000  # 80085704
