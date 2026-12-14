.set noreorder
.set noat

.section .text.setgraphqueue,"ax",@progbits
.balign 4

.globl SetGraphQueue
SetGraphQueue:
    .word 0x3c02800a  # 8006fb0c
    .word 0x9042c172  # 8006fb10
    .word 0x27bdffe0  # 8006fb14
    .word 0xafb00010  # 8006fb18
    .word 0xafb10014  # 8006fb1c
    .word 0x3c11800a  # 8006fb20
    .word 0x2631c171  # 8006fb24
    .word 0xafbf001c  # 8006fb28
    .word 0xafb20018  # 8006fb2c
    .word 0x92320000  # 8006fb30
    .word 0x2c420002  # 8006fb34
    .word 0x14400008  # 8006fb38
    .word 0x00808021  # 8006fb3c
    .word 0x3c048001  # 8006fb40
    .word 0x24845c08  # 8006fb44
    .word 0x3c02800a  # 8006fb48
    .word 0x8c42c16c  # 8006fb4c
    .word 0x00000000  # 8006fb50
    .word 0x0040f809  # 8006fb54
    .word 0x02002821  # 8006fb58
    .word 0x92220000  # 8006fb5c
    .word 0x00000000  # 8006fb60
    .word 0x1202000d  # 8006fb64
    .word 0x02401021  # 8006fb68
    .word 0x3c02800a  # 8006fb6c
    .word 0x8c42c168  # 8006fb70
    .word 0x00000000  # 8006fb74
    .word 0x8c420034  # 8006fb78
    .word 0x00000000  # 8006fb7c
    .word 0x0040f809  # 8006fb80
    .word 0x24040001  # 8006fb84
    .word 0x24040002  # 8006fb88
    .word 0x00002821  # 8006fb8c
    .word 0x0c01b5dc  # 8006fb90
    .word 0xa2300000  # 8006fb94
    .word 0x02401021  # 8006fb98
    .word 0x8fbf001c  # 8006fb9c
    .word 0x8fb20018  # 8006fba0
    .word 0x8fb10014  # 8006fba4
    .word 0x8fb00010  # 8006fba8
    .word 0x27bd0020  # 8006fbac
    .word 0x03e00008  # 8006fbb0
    .word 0x00000000  # 8006fbb4
