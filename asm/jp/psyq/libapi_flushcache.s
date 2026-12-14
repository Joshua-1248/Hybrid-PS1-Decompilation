.set noreorder
.set noat

.section .text.libapi_flushcache,"ax",@progbits
.balign 4

.globl FlushCache
FlushCache:
    .word 0x240a00a0  # 8006d344
    .word 0x01400008  # 8006d348
    .word 0x24090044  # 8006d34c
    .word 0x00000000  # 8006d350
