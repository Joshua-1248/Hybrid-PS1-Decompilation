.set noreorder
.set noat

.section .text.libapi_getsp,"ax",@progbits
.balign 4

.globl GetSp
GetSp:
    .word 0x03e00008  # 8006ca70
    .word 0x03a01021  # 8006ca74
