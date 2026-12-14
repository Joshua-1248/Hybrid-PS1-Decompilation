.set noreorder
.set noat

.section .text.patch_pad,"ax",@progbits
.balign 4

.globl _patch_pad
_patch_pad:
    .word 0x3c01800a  # 8006d2dc
    .word 0xac3fe6d4  # 8006d2e0
    .word 0x0c01b264  # 8006d2e4
    .word 0x00000000  # 8006d2e8
    .word 0x240a00b0  # 8006d2ec
    .word 0x0140f809  # 8006d2f0
    .word 0x24090057  # 8006d2f4
    .word 0x8c42016c  # 8006d2f8
    .word 0x3c01800a  # 8006d2fc
    .word 0x20430884  # 8006d300
    .word 0xac23e6dc  # 8006d304
    .word 0x3c01800a  # 8006d308
    .word 0x20430894  # 8006d30c
    .word 0x2409000b  # 8006d310
    .word 0xac23e6e0  # 8006d314
    .word 0x2529ffff  # 8006d318
    .word 0xac400594  # 8006d31c
    .word 0x1520fffd  # 8006d320
    .word 0x24420004  # 8006d324
    .word 0x0c01b4d1  # 8006d328
    .word 0x00000000  # 8006d32c
    .word 0x3c1f800a  # 8006d330
    .word 0x8fffe6d4  # 8006d334
    .word 0x00000000  # 8006d338
    .word 0x03e00008  # 8006d33c
    .word 0x00000000  # 8006d340
