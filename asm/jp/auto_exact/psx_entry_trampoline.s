.set noreorder
.set noat

.section .text.psx_entry_trampoline,"ax",@progbits
.balign 4

.globl psx_entry_trampoline
psx_entry_trampoline:
    .word 0x3c1c800a  # 8006c8c0
    .word 0x279cd054  # 8006c8c4
    .word 0x080110b1  # 8006c8c8
    .word 0x00000000  # 8006c8cc
