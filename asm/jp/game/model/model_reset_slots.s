.set noreorder
.set noat

.section .text.model_reset_slots,"ax",@progbits
.balign 4

.globl model_reset_slots
model_reset_slots:
    .word 0x3c020007  # 80029da4
    .word 0x3442f000  # 80029da8
    .word 0x3c038010  # 80029dac
    .word 0x246318d8  # 80029db0
    .word 0x24060001  # 80029db4
    .word 0x3c048009  # 80029db8
    .word 0x8c84b110  # 80029dbc
    .word 0x24650004  # 80029dc0
    .word 0xaf821900  # 80029dc4
    .word 0xa780176a  # 80029dc8
    .word 0xac600000  # 80029dcc
    .word 0xaf841890  # 80029dd0
    .word 0xaca00000  # 80029dd4
    .word 0xaca00004  # 80029dd8
    .word 0x24c60002  # 80029ddc
    .word 0x2cc2005f  # 80029de0
    .word 0x1440fffb  # 80029de4
    .word 0x24a50008  # 80029de8
    .word 0x03e00008  # 80029dec
    .word 0x00000000  # 80029df0
