.set noreorder
.set noat

.section .text.libapi_setmem,"ax",@progbits
.balign 4

.globl SetMem
SetMem:
    .word 0x240a00a0  # 8006c930
    .word 0x01400008  # 8006c934
    .word 0x2409009f  # 8006c938
    .word 0x00000000  # 8006c93c
