.set noreorder
.set noat

.section .text.libapi_pad_init2,"ax",@progbits
.balign 4

.globl PAD_init2
PAD_init2:
    .word 0x240a00b0  # 8006d284
    .word 0x01400008  # 8006d288
    .word 0x24090015  # 8006d28c
    .word 0x00000000  # 8006d290
