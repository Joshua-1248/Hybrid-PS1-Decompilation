.set noreorder
.set noat

.section .text.auto_func_80081bf8,"ax",@progbits
.balign 4

.globl CdFlush
CdFlush:
    .word 0x27bdffe8  # 80081bf8
    .word 0xafbf0010  # 80081bfc
    .word 0x0c020c94  # 80081c00
    .word 0x00000000  # 80081c04
    .word 0x8fbf0010  # 80081c08
    .word 0x27bd0018  # 80081c0c
    .word 0x03e00008  # 80081c10
    .word 0x00000000  # 80081c14
