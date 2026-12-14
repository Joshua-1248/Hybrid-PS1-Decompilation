.set noreorder
.set noat

.section .text.room_get_draw_order_list,"ax",@progbits
.balign 4

.globl room_get_draw_order_list
room_get_draw_order_list:
    .word 0x00042040  # 8006595c
    .word 0x3c01800a  # 80065960
    .word 0x00240821  # 80065964
    .word 0x94226088  # 80065968
    .word 0x3c03800a  # 8006596c
    .word 0x24636888  # 80065970
    .word 0x00021040  # 80065974
    .word 0x03e00008  # 80065978
    .word 0x00431021  # 8006597c
