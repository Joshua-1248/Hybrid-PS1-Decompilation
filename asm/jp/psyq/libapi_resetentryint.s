.set noreorder
.set noat

.section .text.libapi_resetentryint,"ax",@progbits
.balign 4

.globl ResetEntryInt
ResetEntryInt:
    .word 0x240a00b0  # 8006de30
    .word 0x01400008  # 8006de34
    .word 0x24090018  # 8006de38
    .word 0x00000000  # 8006de3c
