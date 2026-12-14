.set noreorder
.set noat

.section .text.startintr,"ax",@progbits
.balign 4

.globl startIntr
startIntr:
    .word 0x27bdffe8  # 8006d8a8
    .word 0xafb00010  # 8006d8ac
    .word 0x3c108009  # 8006d8b0
    .word 0x26106d10  # 8006d8b4
    .word 0xafbf0014  # 8006d8b8
    .word 0x96020000  # 8006d8bc
    .word 0x00000000  # 8006d8c0
    .word 0x1440002a  # 8006d8c4
    .word 0x00001021  # 8006d8c8
    .word 0x3c038009  # 8006d8cc
    .word 0x8c637d9c  # 8006d8d0
    .word 0x3c028009  # 8006d8d4
    .word 0x8c427da0  # 8006d8d8
    .word 0x3c053333  # 8006d8dc
    .word 0xa4400000  # 8006d8e0
    .word 0x94420000  # 8006d8e4
    .word 0x34a53333  # 8006d8e8
    .word 0xa4620000  # 8006d8ec
    .word 0x3c028009  # 8006d8f0
    .word 0x8c427da4  # 8006d8f4
    .word 0x02002021  # 8006d8f8
    .word 0xac450000  # 8006d8fc
    .word 0x0c01b77d  # 8006d900
    .word 0x2405041a  # 8006d904
    .word 0x0c02133e  # 8006d908
    .word 0x26040038  # 8006d90c
    .word 0x10400003  # 8006d910
    .word 0x00000000  # 8006d914
    .word 0x0c01b661  # 8006d918
    .word 0x00000000  # 8006d91c
    .word 0x3c108009  # 8006d920
    .word 0x26106d4c  # 8006d924
    .word 0x2604fffc  # 8006d928
    .word 0x26020fdc  # 8006d92c
    .word 0x0c01b790  # 8006d930
    .word 0xae020000  # 8006d934
    .word 0x24020001  # 8006d938
    .word 0x0c01b794  # 8006d93c
    .word 0xa602ffc4  # 8006d940
    .word 0x3c038009  # 8006d944
    .word 0x8c637d98  # 8006d948
    .word 0x0c01b7de  # 8006d94c
    .word 0xac620014  # 8006d950
    .word 0x3c048009  # 8006d954
    .word 0x8c847d98  # 8006d958
    .word 0x0c01b242  # 8006d95c
    .word 0xac820004  # 8006d960
    .word 0x0c01b268  # 8006d964
    .word 0x2610ffc4  # 8006d968
    .word 0x02001021  # 8006d96c
    .word 0x8fbf0014  # 8006d970
    .word 0x8fb00010  # 8006d974
    .word 0x27bd0018  # 8006d978
    .word 0x03e00008  # 8006d97c
    .word 0x00000000  # 8006d980
