.set noreorder
.set noat

.section .text.auto_leaf_80081cd8,"ax",@progbits
.balign 4

.globl CdSyncCallback
CdSyncCallback:
    .word 0x3c02800a  # 80081cd8
    .word 0x8c42ccec  # 80081cdc
    .word 0x3c01800a  # 80081ce0
    .word 0xac24ccec  # 80081ce4
    .word 0x03e00008  # 80081ce8
    .word 0x00000000  # 80081cec
