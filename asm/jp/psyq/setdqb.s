.set noreorder
.set noat

.section .text.setdqb,"ax",@progbits
.balign 4

.globl SetDQB
SetDQB:
    .word 0x48c4e000  # 8006e850
    .word 0x03e00008  # 8006e854
    .word 0x00000000  # 8006e858
