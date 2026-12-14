.set noreorder
.set noat

.section .text.libapi_deliverevent,"ax",@progbits
.balign 4

.globl DeliverEvent
DeliverEvent:
    .word 0x240a00b0  # 80074dc0
    .word 0x01400008  # 80074dc4
    .word 0x24090007  # 80074dc8
    .word 0x00000000  # 80074dcc
