.set noreorder
.set noat

.section .text.stopintr,"ax",@progbits
.balign 4

.globl stopIntr
stopIntr:
    .word 0x27bdffe8  # 8006dcc0
    .word 0xafb00010  # 8006dcc4
    .word 0x3c108009  # 8006dcc8
    .word 0x26106d10  # 8006dccc
    .word 0xafbf0014  # 8006dcd0
    .word 0x96020000  # 8006dcd4
    .word 0x00000000  # 8006dcd8
    .word 0x1040001e  # 8006dcdc
    .word 0x00001021  # 8006dce0
    .word 0x0c01b264  # 8006dce4
    .word 0x00000000  # 8006dce8
    .word 0x3c028009  # 8006dcec
    .word 0x8c427da0  # 8006dcf0
    .word 0x3c048009  # 8006dcf4
    .word 0x8c847da4  # 8006dcf8
    .word 0x94430000  # 8006dcfc
    .word 0x3c018009  # 8006dd00
    .word 0xa4236d42  # 8006dd04
    .word 0x8c830000  # 8006dd08
    .word 0x3c048009  # 8006dd0c
    .word 0x8c847d9c  # 8006dd10
    .word 0x3c018009  # 8006dd14
    .word 0xac236d44  # 8006dd18
    .word 0xa4400000  # 8006dd1c
    .word 0x94420000  # 8006dd20
    .word 0x00000000  # 8006dd24
    .word 0xa4820000  # 8006dd28
    .word 0x3c048009  # 8006dd2c
    .word 0x8c847da4  # 8006dd30
    .word 0x3c037777  # 8006dd34
    .word 0x8c820000  # 8006dd38
    .word 0x34637777  # 8006dd3c
    .word 0x00431024  # 8006dd40
    .word 0xac820000  # 8006dd44
    .word 0x0c01b78c  # 8006dd48
    .word 0x00000000  # 8006dd4c
    .word 0x02001021  # 8006dd50
    .word 0xa4400000  # 8006dd54
    .word 0x8fbf0014  # 8006dd58
    .word 0x8fb00010  # 8006dd5c
    .word 0x27bd0018  # 8006dd60
    .word 0x03e00008  # 8006dd64
    .word 0x00000000  # 8006dd68
