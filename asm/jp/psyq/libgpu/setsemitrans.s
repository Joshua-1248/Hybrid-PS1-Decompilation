.set noreorder
.set noat

.section .text.setsemitrans,"ax",@progbits
.balign 4

.globl SetSemiTrans
SetSemiTrans:
    .word 0x10a00004  # 8006f2fc
    .word 0x00000000  # 8006f300
    .word 0x90820007  # 8006f304
    .word 0x0801bcc7  # 8006f308
    .word 0x34420002  # 8006f30c
    .word 0x90820007  # 8006f310
    .word 0x00000000  # 8006f314
    .word 0x304200fd  # 8006f318
    .word 0x03e00008  # 8006f31c
    .word 0xa0820007  # 8006f320
