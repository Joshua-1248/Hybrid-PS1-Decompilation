.set noreorder
.set noat

.section .text.libapi_puts,"ax",@progbits
.balign 4

.globl puts
puts:
    .word 0x240a00b0  # 80084cd0
    .word 0x01400008  # 80084cd4
    .word 0x2409003f  # 80084cd8
    .word 0x00000000  # 80084cdc
