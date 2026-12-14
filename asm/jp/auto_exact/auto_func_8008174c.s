.set noreorder
.set noat

.section .text.SpuIsTransferCompleted,"ax",@progbits
.balign 4

.globl SpuIsTransferCompleted
SpuIsTransferCompleted:
    .word 0x3c02800a  # 8008174c
    .word 0x8c42c2fc  # 80081750
    .word 0x27bdffe0  # 80081754
    .word 0xafb10014  # 80081758
    .word 0x00808821  # 8008175c
    .word 0xafb00010  # 80081760
    .word 0x24100001  # 80081764
    .word 0x10500006  # 80081768
    .word 0xafbf0018  # 8008176c
    .word 0x3c02800a  # 80081770
    .word 0x8c42c2c4  # 80081774
    .word 0x00000000  # 80081778
    .word 0x14500003  # 8008177c
    .word 0x00000000  # 80081780
    .word 0x080205f7  # 80081784
    .word 0x24020001  # 80081788
    .word 0x3c04800a  # 8008178c
    .word 0x8c84c2f4  # 80081790
    .word 0x0c01b258  # 80081794
    .word 0x00000000  # 80081798
    .word 0x1630000b  # 8008179c
    .word 0x00000000  # 800817a0
    .word 0x1440000b  # 800817a4
    .word 0x24020001  # 800817a8
    .word 0x3c04800a  # 800817ac
    .word 0x8c84c2f4  # 800817b0
    .word 0x0c01b258  # 800817b4
    .word 0x00000000  # 800817b8
    .word 0x1040fffb  # 800817bc
    .word 0x24020001  # 800817c0
    .word 0x080205f5  # 800817c4
    .word 0x00000000  # 800817c8
    .word 0x14500003  # 800817cc
    .word 0x00000000  # 800817d0
    .word 0x3c01800a  # 800817d4
    .word 0xac22c2c4  # 800817d8
    .word 0x8fbf0018  # 800817dc
    .word 0x8fb10014  # 800817e0
    .word 0x8fb00010  # 800817e4
    .word 0x27bd0020  # 800817e8
    .word 0x03e00008  # 800817ec
    .word 0x00000000  # 800817f0
