.set noreorder
.set noat

.section .text.libapi_exitcriticalsection,"ax",@progbits
.balign 4

.globl ExitCriticalSection
ExitCriticalSection:
    .word 0x24040002  # 8006c9a0
    .word 0x0000000c  # 8006c9a4
    .word 0x03e00008  # 8006c9a8
    .word 0x00000000  # 8006c9ac
