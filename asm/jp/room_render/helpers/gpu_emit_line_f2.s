.set noreorder
.set noat

.section .text.gpu_emit_line_f2,"ax",@progbits
.balign 4

.globl gpu_emit_line_f2
gpu_emit_line_f2:
    .word 0x3c03800a  # 8002f994
    .word 0x8c63e888  # 8002f998
    .word 0x93aa0010  # 8002f99c
    .word 0x24620010  # 8002f9a0
    .word 0x3c01800a  # 8002f9a4
    .word 0xac22e888  # 8002f9a8
    .word 0x24020003  # 8002f9ac
    .word 0xa0620003  # 8002f9b0
    .word 0x8c680000  # 8002f9b4
    .word 0x24020040  # 8002f9b8
    .word 0xa0620007  # 8002f9bc
    .word 0x8c820000  # 8002f9c0
    .word 0x3c0900ff  # 8002f9c4
    .word 0xac620008  # 8002f9c8
    .word 0x8ca20000  # 8002f9cc
    .word 0x3529ffff  # 8002f9d0
    .word 0xa0660004  # 8002f9d4
    .word 0xa0670005  # 8002f9d8
    .word 0xa06a0006  # 8002f9dc
    .word 0xac62000c  # 8002f9e0
    .word 0x3c04800a  # 8002f9e4
    .word 0x8c84e78c  # 8002f9e8
    .word 0x3c05ff00  # 8002f9ec
    .word 0x8c820080  # 8002f9f0
    .word 0x01054024  # 8002f9f4
    .word 0x00491024  # 8002f9f8
    .word 0x01024025  # 8002f9fc
    .word 0xac680000  # 8002fa00
    .word 0x8c820080  # 8002fa04
    .word 0x00691824  # 8002fa08
    .word 0x00451024  # 8002fa0c
    .word 0x00431025  # 8002fa10
    .word 0x03e00008  # 8002fa14
    .word 0xac820080  # 8002fa18
