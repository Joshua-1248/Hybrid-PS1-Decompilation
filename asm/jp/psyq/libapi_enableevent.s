.set noreorder
.set noat

.section .text.libapi_enableevent,"ax",@progbits
.balign 4

.globl EnableEvent
EnableEvent:
    .word 0x240a00b0  # 8006c970
    .word 0x01400008  # 8006c974
    .word 0x2409000c  # 8006c978
    .word 0x00000000  # 8006c97c
