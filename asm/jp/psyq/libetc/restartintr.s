.set noreorder
.set noat

.section .text.restartintr,"ax",@progbits
.balign 4

.globl restartIntr
restartIntr:
    .word 0x27bdffe8  # 8006dd6c
    .word 0xafb00010  # 8006dd70
    .word 0x3c108009  # 8006dd74
    .word 0x26106d10  # 8006dd78
    .word 0xafbf0014  # 8006dd7c
    .word 0x96020000  # 8006dd80
    .word 0x00000000  # 8006dd84
    .word 0x14400014  # 8006dd88
    .word 0x00000000  # 8006dd8c
    .word 0x0c01b790  # 8006dd90
    .word 0x26040038  # 8006dd94
    .word 0x3c048009  # 8006dd98
    .word 0x8c847da0  # 8006dd9c
    .word 0x3c038009  # 8006dda0
    .word 0x94636d42  # 8006dda4
    .word 0x24020001  # 8006dda8
    .word 0xa6020000  # 8006ddac
    .word 0xa4830000  # 8006ddb0
    .word 0x3c038009  # 8006ddb4
    .word 0x8c637da4  # 8006ddb8
    .word 0x3c028009  # 8006ddbc
    .word 0x8c426d44  # 8006ddc0
    .word 0x00000000  # 8006ddc4
    .word 0xac620000  # 8006ddc8
    .word 0x0c01b268  # 8006ddcc
    .word 0x00000000  # 8006ddd0
    .word 0x0801b778  # 8006ddd4
    .word 0x02001021  # 8006ddd8
    .word 0x00001021  # 8006dddc
    .word 0x8fbf0014  # 8006dde0
    .word 0x8fb00010  # 8006dde4
    .word 0x27bd0018  # 8006dde8
    .word 0x03e00008  # 8006ddec
    .word 0x00000000  # 8006ddf0
