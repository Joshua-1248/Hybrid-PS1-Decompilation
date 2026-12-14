.set noreorder
.set noat

.section .text.gpu_sync_reset_render_state,"ax",@progbits
.balign 4

.globl gpu_sync_reset_render_state
gpu_sync_reset_render_state:
    .word 0x27bdffe8  # 80048a90
    .word 0x24020002  # 80048a94
    .word 0xafbf0010  # 80048a98
    .word 0x3c01800a  # 80048a9c
    .word 0xac22e868  # 80048aa0
    .word 0x0c01bf34  # 80048aa4
    .word 0x00002021  # 80048aa8
    .word 0x24020001  # 80048aac
    .word 0xaf801750  # 80048ab0
    .word 0xaf821898  # 80048ab4
    .word 0x2402fffe  # 80048ab8
    .word 0x3c01800a  # 80048abc
    .word 0xac22e868  # 80048ac0
    .word 0x8fbf0010  # 80048ac4
    .word 0x27bd0018  # 80048ac8
    .word 0x03e00008  # 80048acc
    .word 0x00000000  # 80048ad0
