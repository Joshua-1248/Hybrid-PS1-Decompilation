.set noreorder
.set noat

.section .text.IsVSync,"ax",@progbits
.balign 4

.globl _IsVSync
_IsVSync:
    .word 0x3c038009  # 8006d214
    .word 0x8c636c9c  # 8006d218
    .word 0x00000000  # 8006d21c
    .word 0x8c620004  # 8006d220
    .word 0x00000000  # 8006d224
    .word 0x30420001  # 8006d228
    .word 0x10400007  # 8006d22c
    .word 0x00001021  # 8006d230
    .word 0x8c620000  # 8006d234
    .word 0x00000000  # 8006d238
    .word 0x30420001  # 8006d23c
    .word 0x14400002  # 8006d240
    .word 0x24020001  # 8006d244
    .word 0x00001021  # 8006d248
    .word 0x03e00008  # 8006d24c
    .word 0x00000000  # 8006d250
