.set noreorder
.set noat

.section .text.RemovePatchPad,"ax",@progbits
.balign 4

.globl RemovePatchPad
RemovePatchPad:
    .word 0x27bdffe8  # 8006d174
    .word 0xafbf0010  # 8006d178
    .word 0x0c01b264  # 8006d17c
    .word 0x00000000  # 8006d180
    .word 0x3c05800d  # 8006d184
    .word 0x24a57b78  # 8006d188
    .word 0x0c01b4a9  # 8006d18c
    .word 0x24040001  # 8006d190
    .word 0x0c01b268  # 8006d194
    .word 0x00000000  # 8006d198
    .word 0x8fbf0010  # 8006d19c
    .word 0x24020001  # 8006d1a0
    .word 0x03e00008  # 8006d1a4
    .word 0x27bd0018  # 8006d1a8
