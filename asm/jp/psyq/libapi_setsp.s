.set noreorder
.set noat

.section .text.libapi_setsp,"ax",@progbits
.balign 4

.globl SetSp
SetSp:
    .word 0x03a01021  # 8006c9b0
    .word 0x03e00008  # 8006c9b4
    .word 0x0080e821  # 8006c9b8
