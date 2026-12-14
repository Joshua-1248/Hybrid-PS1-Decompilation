.set noreorder
.set noat

.section .text.libapi_hookentryint,"ax",@progbits
.balign 4

.globl HookEntryInt
HookEntryInt:
    .word 0x240a00b0  # 8006de40
    .word 0x01400008  # 8006de44
    .word 0x24090019  # 8006de48
    .word 0x00000000  # 8006de4c
