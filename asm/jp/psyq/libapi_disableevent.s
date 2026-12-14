.set noreorder
.set noat

.section .text.libapi_disableevent,"ax",@progbits
.balign 4

.globl DisableEvent
DisableEvent:
    .word 0x240a00b0  # 8006c980
    .word 0x01400008  # 8006c984
    .word 0x2409000d  # 8006c988
    .word 0x00000000  # 8006c98c
