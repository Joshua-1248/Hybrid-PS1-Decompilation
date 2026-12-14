.set noreorder
.set noat

.section .text.gpu_check_rect,"ax",@progbits
.balign 4

.globl gpu_check_rect
gpu_check_rect:
    .word 0x27bdffe0  # 8006fd3c
    .word 0x00804021  # 8006fd40
    .word 0xafb00018  # 8006fd44
    .word 0x00a08021  # 8006fd48
    .word 0x3c03800a  # 8006fd4c
    .word 0x9063c172  # 8006fd50
    .word 0x24020001  # 8006fd54
    .word 0x10620006  # 8006fd58
    .word 0xafbf001c  # 8006fd5c
    .word 0x24020002  # 8006fd60
    .word 0x10620029  # 8006fd64
    .word 0x00000000  # 8006fd68
    .word 0x0801bf94  # 8006fd6c
    .word 0x00000000  # 8006fd70
    .word 0x86050004  # 8006fd74
    .word 0x3c03800a  # 8006fd78
    .word 0x8463c174  # 8006fd7c
    .word 0x00000000  # 8006fd80
    .word 0x0065102a  # 8006fd84
    .word 0x1440001c  # 8006fd88
    .word 0x00000000  # 8006fd8c
    .word 0x86070000  # 8006fd90
    .word 0x00000000  # 8006fd94
    .word 0x00a71021  # 8006fd98
    .word 0x0062102a  # 8006fd9c
    .word 0x14400016  # 8006fda0
    .word 0x00000000  # 8006fda4
    .word 0x86030002  # 8006fda8
    .word 0x3c04800a  # 8006fdac
    .word 0x8484c176  # 8006fdb0
    .word 0x00000000  # 8006fdb4
    .word 0x0083102a  # 8006fdb8
    .word 0x1440000f  # 8006fdbc
    .word 0x00000000  # 8006fdc0
    .word 0x86060006  # 8006fdc4
    .word 0x00000000  # 8006fdc8
    .word 0x00661021  # 8006fdcc
    .word 0x0082102a  # 8006fdd0
    .word 0x14400009  # 8006fdd4
    .word 0x00000000  # 8006fdd8
    .word 0x18a00007  # 8006fddc
    .word 0x00000000  # 8006fde0
    .word 0x04e00005  # 8006fde4
    .word 0x00000000  # 8006fde8
    .word 0x04600003  # 8006fdec
    .word 0x00000000  # 8006fdf0
    .word 0x1cc00016  # 8006fdf4
    .word 0x00000000  # 8006fdf8
    .word 0x3c048001  # 8006fdfc
    .word 0x24845c60  # 8006fe00
    .word 0x0801bf85  # 8006fe04
    .word 0x00000000  # 8006fe08
    .word 0x3c048001  # 8006fe0c
    .word 0x24845c80  # 8006fe10
    .word 0x3c02800a  # 8006fe14
    .word 0x8c42c16c  # 8006fe18
    .word 0x00000000  # 8006fe1c
    .word 0x0040f809  # 8006fe20
    .word 0x01002821  # 8006fe24
    .word 0x86050000  # 8006fe28
    .word 0x86060002  # 8006fe2c
    .word 0x86070004  # 8006fe30
    .word 0x86020006  # 8006fe34
    .word 0x3c03800a  # 8006fe38
    .word 0x8c63c16c  # 8006fe3c
    .word 0x3c048001  # 8006fe40
    .word 0x24845c6c  # 8006fe44
    .word 0x0060f809  # 8006fe48
    .word 0xafa20010  # 8006fe4c
    .word 0x8fbf001c  # 8006fe50
    .word 0x8fb00018  # 8006fe54
    .word 0x27bd0020  # 8006fe58
    .word 0x03e00008  # 8006fe5c
    .word 0x00000000  # 8006fe60
