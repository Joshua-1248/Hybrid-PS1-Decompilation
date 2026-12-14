.set noreorder
.set noat

.section .text.gpu_emit_tile1,"ax",@progbits
.balign 4

.globl gpu_emit_tile1
gpu_emit_tile1:
    .word 0x3c03800a  # 8002f918
    .word 0x8c63e888  # 8002f91c
    .word 0x3c0900ff  # 8002f920
    .word 0x2462000c  # 8002f924
    .word 0x3c01800a  # 8002f928
    .word 0xac22e888  # 8002f92c
    .word 0x24020002  # 8002f930
    .word 0xa0620003  # 8002f934
    .word 0x24020068  # 8002f938
    .word 0xa0620007  # 8002f93c
    .word 0x8c820000  # 8002f940
    .word 0x3529ffff  # 8002f944
    .word 0xa0650004  # 8002f948
    .word 0x3c05ff00  # 8002f94c
    .word 0xa0660005  # 8002f950
    .word 0xa0670006  # 8002f954
    .word 0xac620008  # 8002f958
    .word 0x3c04800a  # 8002f95c
    .word 0x8c84e78c  # 8002f960
    .word 0x8c680000  # 8002f964
    .word 0x8c820080  # 8002f968
    .word 0x01054024  # 8002f96c
    .word 0x00491024  # 8002f970
    .word 0x01024025  # 8002f974
    .word 0xac680000  # 8002f978
    .word 0x8c820080  # 8002f97c
    .word 0x00691824  # 8002f980
    .word 0x00451024  # 8002f984
    .word 0x00431025  # 8002f988
    .word 0x03e00008  # 8002f98c
    .word 0xac820080  # 8002f990
