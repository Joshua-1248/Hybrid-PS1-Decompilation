.set noreorder
.set noat

.section .text.SetPatchPad,"ax",@progbits
.balign 4

.globl SetPatchPad
SetPatchPad:
    .word 0x27bdffe8  # 8006d0f4
    .word 0xafbf0014  # 8006d0f8
    .word 0x0c01b264  # 8006d0fc
    .word 0xafb00010  # 8006d100
    .word 0x24040001  # 8006d104
    .word 0x3c03800d  # 8006d108
    .word 0x24637b7c  # 8006d10c
    .word 0x2470fffc  # 8006d110
    .word 0x3c028007  # 8006d114
    .word 0x2442d1ac  # 8006d118
    .word 0xac620000  # 8006d11c
    .word 0x3c028007  # 8006d120
    .word 0x2442d214  # 8006d124
    .word 0x3c01800d  # 8006d128
    .word 0xac227b80  # 8006d12c
    .word 0x3c01800d  # 8006d130
    .word 0xac207b78  # 8006d134
    .word 0x3c01800d  # 8006d138
    .word 0xac207b84  # 8006d13c
    .word 0x0c01b4a9  # 8006d140
    .word 0x02002821  # 8006d144
    .word 0x24040001  # 8006d148
    .word 0x0c01b4a5  # 8006d14c
    .word 0x02002821  # 8006d150
    .word 0x0c01b268  # 8006d154
    .word 0x00000000  # 8006d158
    .word 0x24020001  # 8006d15c
    .word 0x8fbf0014  # 8006d160
    .word 0x8fb00010  # 8006d164
    .word 0x27bd0018  # 8006d168
    .word 0x03e00008  # 8006d16c
    .word 0x00000000  # 8006d170
