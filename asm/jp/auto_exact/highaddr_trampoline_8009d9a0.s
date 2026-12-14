.set noreorder
.set noat

.section .text.highaddr_trampoline_8009d9a0,"ax",@progbits
.balign 4

.globl highaddr_trampoline_8009d9a0
highaddr_trampoline_8009d9a0:
    .word 0x3c1d800a  # 8009d9a0
    .word 0x8fbdd5a0  # 8009d9a4
    .word 0x3c1f8003  # 8009d9a8
    .word 0x27ff85b4  # 8009d9ac
    .word 0x3c04800a  # 8009d9b0
    .word 0x2484d9c4  # 8009d9b4
    .word 0x24051313  # 8009d9b8
    .word 0x03e00008  # 8009d9bc
    .word 0x00000000  # 8009d9c0
