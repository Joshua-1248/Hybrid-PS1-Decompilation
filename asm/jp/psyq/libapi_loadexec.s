.set noreorder
.set noat

.section .text.libapi_loadexec,"ax",@progbits
.balign 4

.globl LoadExec
LoadExec:
    .word 0x240a00a0  # 8006c8d0
    .word 0x01400008  # 8006c8d4
    .word 0x24090051  # 8006c8d8
    .word 0x00000000  # 8006c8dc
