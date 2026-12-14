.set noreorder
.set noat

.section .text.libapi_testevent,"ax",@progbits
.balign 4

.globl TestEvent
TestEvent:
    .word 0x240a00b0  # 8006c960
    .word 0x01400008  # 8006c964
    .word 0x2409000b  # 8006c968
    .word 0x00000000  # 8006c96c
