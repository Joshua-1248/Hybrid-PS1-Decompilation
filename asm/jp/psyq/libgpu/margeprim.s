.set noreorder
.set noat

.section .text.margeprim,"ax",@progbits
.balign 4

.globl MargePrim
MargePrim:
    .word 0x90820003  # 8006f618
    .word 0x90a30003  # 8006f61c
    .word 0x00000000  # 8006f620
    .word 0x00431021  # 8006f624
    .word 0x24430001  # 8006f628
    .word 0x28620011  # 8006f62c
    .word 0x10400004  # 8006f630
    .word 0x00001021  # 8006f634
    .word 0xa0830003  # 8006f638
    .word 0x0801bd92  # 8006f63c
    .word 0xaca00000  # 8006f640
    .word 0x2402ffff  # 8006f644
    .word 0x03e00008  # 8006f648
    .word 0x00000000  # 8006f64c
