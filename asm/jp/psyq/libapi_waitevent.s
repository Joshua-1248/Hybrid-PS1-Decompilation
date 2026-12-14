.set noreorder
.set noat

.section .text.libapi_waitevent,"ax",@progbits
.balign 4

.globl WaitEvent
WaitEvent:
    .word 0x240a00b0  # 8007ceb4
    .word 0x01400008  # 8007ceb8
    .word 0x2409000a  # 8007cebc
    .word 0x00000000  # 8007cec0
