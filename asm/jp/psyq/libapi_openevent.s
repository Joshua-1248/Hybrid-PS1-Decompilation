.set noreorder
.set noat

.section .text.libapi_openevent,"ax",@progbits
.balign 4

.globl OpenEvent
OpenEvent:
    .word 0x240a00b0  # 8006c940
    .word 0x01400008  # 8006c944
    .word 0x24090008  # 8006c948
    .word 0x00000000  # 8006c94c
