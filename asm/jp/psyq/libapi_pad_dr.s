.set noreorder
.set noat

.section .text.libapi_pad_dr,"ax",@progbits
.balign 4

.globl PAD_dr
PAD_dr:
    .word 0x240a00b0  # 8006d50c
    .word 0x01400008  # 8006d510
    .word 0x24090016  # 8006d514
    .word 0x00000000  # 8006d518
