.set noreorder
.set noat

.section .text.getdispenv,"ax",@progbits
.balign 4

.globl GetDispEnv
GetDispEnv:
    .word 0x27bdffe8  # 80070a44
    .word 0xafb00010  # 80070a48
    .word 0x00808021  # 80070a4c
    .word 0x3c05800a  # 80070a50
    .word 0x24a5c1dc  # 80070a54
    .word 0xafbf0014  # 80070a58
    .word 0x0c021356  # 80070a5c
    .word 0x24060014  # 80070a60
    .word 0x02001021  # 80070a64
    .word 0x8fbf0014  # 80070a68
    .word 0x8fb00010  # 80070a6c
    .word 0x27bd0018  # 80070a70
    .word 0x03e00008  # 80070a74
    .word 0x00000000  # 80070a78
