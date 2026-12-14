.set noreorder
.set noat

.section .text.set_geom_screen,"ax",@progbits
.balign 4

.globl SetGeomScreen
SetGeomScreen:
    .word 0x48c4d000  # 8006e89c
    .word 0x03e00008  # 8006e8a0
    .word 0x00000000  # 8006e8a4
