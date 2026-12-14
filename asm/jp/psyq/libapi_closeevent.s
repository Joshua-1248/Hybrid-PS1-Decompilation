.set noreorder
.set noat

.section .text.libapi_closeevent,"ax",@progbits
.balign 4

.globl CloseEvent
CloseEvent:
    .word 0x240a00b0  # 8006c950
    .word 0x01400008  # 8006c954
    .word 0x24090009  # 8006c958
    .word 0x00000000  # 8006c95c
