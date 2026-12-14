.set noreorder
.set noat

.section .text.set_geom_offset,"ax",@progbits
.balign 4

.globl SetGeomOffset
SetGeomOffset:
    .word 0x00042400  # 8006e87c
    .word 0x00052c00  # 8006e880
    .word 0x48c4c000  # 8006e884
    .word 0x48c5c800  # 8006e888
    .word 0x03e00008  # 8006e88c
    .word 0x00000000  # 8006e890
