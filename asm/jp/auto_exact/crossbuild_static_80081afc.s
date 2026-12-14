.set noreorder
.set noat

.section .text.crossbuild_static_80081afc,"ax",@progbits
.balign 4

.globl libcd_ready_event_callback
libcd_ready_event_callback:
    .word 0x27bdffe8  # 80081afc
    .word 0xafbf0010  # 80081b00
    .word 0x3c04f000  # 80081b04
    .word 0x34840003  # 80081b08
    .word 0x0c01d370  # 80081b0c
    .word 0x24050040  # 80081b10
    .word 0x8fbf0010  # 80081b14
    .word 0x27bd0018  # 80081b18
    .word 0x03e00008  # 80081b1c
    .word 0x00000000  # 80081b20
