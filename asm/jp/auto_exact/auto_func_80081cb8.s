.set noreorder
.set noat

.section .text.auto_func_80081cb8,"ax",@progbits
.balign 4

.globl CdReady
CdReady:
    .word 0x27bdffe8  # 80081cb8
    .word 0xafbf0010  # 80081cbc
    .word 0x0c020ab8  # 80081cc0
    .word 0x00000000  # 80081cc4
    .word 0x8fbf0010  # 80081cc8
    .word 0x27bd0018  # 80081ccc
    .word 0x03e00008  # 80081cd0
    .word 0x00000000  # 80081cd4
