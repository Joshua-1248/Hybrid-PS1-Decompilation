.set noreorder
.set noat

.section .text.setir123,"ax",@progbits
.balign 4

.globl SetIR123
SetIR123:
    .word 0x48844800  # 8006e7b0
    .word 0x48855000  # 8006e7b4
    .word 0x48865800  # 8006e7b8
    .word 0x03e00008  # 8006e7bc
    .word 0x00000000  # 8006e7c0
