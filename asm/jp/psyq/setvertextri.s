.set noreorder
.set noat

.section .text.setvertextri,"ax",@progbits
.balign 4

.globl SetVertexTri
SetVertexTri:
    .word 0xc8800000  # 8006e77c
    .word 0xc8810004  # 8006e780
    .word 0xc8a20000  # 8006e784
    .word 0xc8a30004  # 8006e788
    .word 0xc8c40000  # 8006e78c
    .word 0xc8c50004  # 8006e790
    .word 0x03e00008  # 8006e794
    .word 0x00000000  # 8006e798
