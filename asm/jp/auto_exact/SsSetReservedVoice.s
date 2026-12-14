.set noreorder
.set noat

.section .text.SsSetReservedVoice,"ax",@progbits
.balign 4

.globl SsSetReservedVoice
SsSetReservedVoice:
    .word 0x308300ff  # 80080a0c
    .word 0x2c620019  # 80080a10
    .word 0x10400003  # 80080a14
    .word 0x00000000  # 80080a18
    .word 0x14600003  # 80080a1c
    .word 0x00601021  # 80080a20
    .word 0x0802028d  # 80080a24
    .word 0x240200ff  # 80080a28
    .word 0x3c018010  # 80080a2c
    .word 0xa0240ff8  # 80080a30
    .word 0x03e00008  # 80080a34
    .word 0x00000000  # 80080a38
