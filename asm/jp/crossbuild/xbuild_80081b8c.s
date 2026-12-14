.set noreorder
.set noat

.section .text.xbuild_80081b8c,"ax",@progbits
.balign 4

.globl CdReset
CdReset:
    .word 0x27bdffe8  # 80081b8c
    .word 0xafb00010  # 80081b90
    .word 0x00808021  # 80081b94
    .word 0x24020002  # 80081b98
    .word 0x16020005  # 80081b9c
    .word 0xafbf0014  # 80081ba0
    .word 0x0c020d09  # 80081ba4
    .word 0x00000000  # 80081ba8
    .word 0x080206f9  # 80081bac
    .word 0x24020001  # 80081bb0
    .word 0x0c020d1d  # 80081bb4
    .word 0x00000000  # 80081bb8
    .word 0x14400009  # 80081bbc
    .word 0x00001021  # 80081bc0
    .word 0x24020001  # 80081bc4
    .word 0x16020006  # 80081bc8
    .word 0x00000000  # 80081bcc
    .word 0x0c020ccc  # 80081bd0
    .word 0x00000000  # 80081bd4
    .word 0x14400002  # 80081bd8
    .word 0x00001021  # 80081bdc
    .word 0x24020001  # 80081be0
    .word 0x8fbf0014  # 80081be4
    .word 0x8fb00010  # 80081be8
    .word 0x27bd0018  # 80081bec
    .word 0x03e00008  # 80081bf0
    .word 0x00000000  # 80081bf4
