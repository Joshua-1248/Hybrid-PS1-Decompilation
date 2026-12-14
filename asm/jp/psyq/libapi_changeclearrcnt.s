.set noreorder
.set noat

.section .text.libapi_changeclearrcnt,"ax",@progbits
.balign 4

.globl ChangeClearRCnt
ChangeClearRCnt:
    .word 0x240a00c0  # 8006d700
    .word 0x01400008  # 8006d704
    .word 0x2409000a  # 8006d708
    .word 0x00000000  # 8006d70c
