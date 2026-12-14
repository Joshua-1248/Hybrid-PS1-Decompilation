.set noreorder
.set noat

.section .text.gpu_enable_display,"ax",@progbits
.balign 4

.globl gpu_enable_display
gpu_enable_display:
    .word 0x27bdffe8  # 8004916c
    .word 0xafbf0010  # 80049170
    .word 0x0c01bf0d  # 80049174
    .word 0x24040001  # 80049178
    .word 0x8fbf0010  # 8004917c
    .word 0x27bd0018  # 80049180
    .word 0x03e00008  # 80049184
    .word 0x00000000  # 80049188
