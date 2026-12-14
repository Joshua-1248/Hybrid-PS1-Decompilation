.set noreorder
.set noat

.section .text.EnablePAD,"ax",@progbits
.balign 4

.globl EnablePAD
EnablePAD:
    .word 0x3c09800a  # 8006d2b4
    .word 0x8d29e6dc  # 8006d2b8
    .word 0x00000000  # 8006d2bc
    .word 0x01200008  # 8006d2c0
    .word 0x00000000  # 8006d2c4
