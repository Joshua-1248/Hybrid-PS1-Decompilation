.set noreorder
.set noat

.section .text.libgpu_memset_local,"ax",@progbits
.balign 4

.globl libgpu_memset_local
libgpu_memset_local:
    .word 0x27bdfff8  # 80072878
    .word 0x10c00006  # 8007287c
    .word 0x24c2ffff  # 80072880
    .word 0x2403ffff  # 80072884
    .word 0xa0850000  # 80072888
    .word 0x2442ffff  # 8007288c
    .word 0x1443fffd  # 80072890
    .word 0x24840001  # 80072894
    .word 0x27bd0008  # 80072898
    .word 0x03e00008  # 8007289c
    .word 0x00000000  # 800728a0
