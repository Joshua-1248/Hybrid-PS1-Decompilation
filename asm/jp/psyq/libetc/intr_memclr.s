.set noreorder
.set noat

.section .text.intr_memclr,"ax",@progbits
.balign 4

.globl intr_memclr
intr_memclr:
    .word 0x27bdfff8  # 8006ddf4
    .word 0x10a00006  # 8006ddf8
    .word 0x24a2ffff  # 8006ddfc
    .word 0x2403ffff  # 8006de00
    .word 0xac800000  # 8006de04
    .word 0x2442ffff  # 8006de08
    .word 0x1443fffd  # 8006de0c
    .word 0x24840004  # 8006de10
    .word 0x27bd0008  # 8006de14
    .word 0x03e00008  # 8006de18
    .word 0x00000000  # 8006de1c
