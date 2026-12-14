.set noreorder
.set noat

.section .text.clearimage,"ax",@progbits
.balign 4

.globl ClearImage
ClearImage:
    .word 0x27bdffd8  # 8006fe64
    .word 0xafb3001c  # 8006fe68
    .word 0x00809821  # 8006fe6c
    .word 0x3c048001  # 8006fe70
    .word 0x24845c84  # 8006fe74
    .word 0xafb20018  # 8006fe78
    .word 0x00a09021  # 8006fe7c
    .word 0x02602821  # 8006fe80
    .word 0xafb10014  # 8006fe84
    .word 0x00c08821  # 8006fe88
    .word 0xafb00010  # 8006fe8c
    .word 0xafbf0020  # 8006fe90
    .word 0x0c01bf4f  # 8006fe94
    .word 0x00e08021  # 8006fe98
    .word 0x02602821  # 8006fe9c
    .word 0x321000ff  # 8006fea0
    .word 0x00108400  # 8006fea4
    .word 0x323100ff  # 8006fea8
    .word 0x00118a00  # 8006feac
    .word 0x02118025  # 8006feb0
    .word 0x325200ff  # 8006feb4
    .word 0x3c02800a  # 8006feb8
    .word 0x8c42c168  # 8006febc
    .word 0x24060008  # 8006fec0
    .word 0x8c44000c  # 8006fec4
    .word 0x8c420008  # 8006fec8
    .word 0x00000000  # 8006fecc
    .word 0x0040f809  # 8006fed0
    .word 0x02123825  # 8006fed4
    .word 0x8fbf0020  # 8006fed8
    .word 0x8fb3001c  # 8006fedc
    .word 0x8fb20018  # 8006fee0
    .word 0x8fb10014  # 8006fee4
    .word 0x8fb00010  # 8006fee8
    .word 0x27bd0028  # 8006feec
    .word 0x03e00008  # 8006fef0
    .word 0x00000000  # 8006fef4
