.set noreorder
.set noat

.section .text.libapi_entercriticalsection,"ax",@progbits
.balign 4

.globl EnterCriticalSection
EnterCriticalSection:
    .word 0x24040001  # 8006c990
    .word 0x0000000c  # 8006c994
    .word 0x03e00008  # 8006c998
    .word 0x00000000  # 8006c99c
