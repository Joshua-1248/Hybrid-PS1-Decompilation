.set noreorder
.set noat

.section .text.libapi_memchr,"ax",@progbits
.balign 4

.globl memchr
memchr:
    .word 0x240a00a0  # 800855f4
    .word 0x01400008  # 800855f8
    .word 0x2409002e  # 800855fc
    .word 0x00000000  # 80085600
