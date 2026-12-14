.set noreorder
.set noat

.section .text.load_model,"ax",@progbits
.balign 4

.globl load_model
load_model:
    .word 0x27bdffd8  # 8002a000
    .word 0xafb20018  # 8002a004
    .word 0x00a09021  # 8002a008
    .word 0x3c028010  # 8002a00c
    .word 0x244218d8  # 8002a010
    .word 0x00121880  # 8002a014
    .word 0xafb3001c  # 8002a018
    .word 0x00629821  # 8002a01c
    .word 0xafbf0020  # 8002a020
    .word 0xafb10014  # 8002a024
    .word 0xafb00010  # 8002a028
    .word 0x8e620000  # 8002a02c
    .word 0x00000000  # 8002a030
    .word 0x10400008  # 8002a034
    .word 0x00808021  # 8002a038
    .word 0x3c048001  # 8002a03c
    .word 0x24841c38  # 8002a040
    .word 0x02002821  # 8002a044
    .word 0x0c02135e  # 8002a048
    .word 0x02403021  # 8002a04c
    .word 0x0800a834  # 8002a050
    .word 0x00001021  # 8002a054
    .word 0x8f851890  # 8002a058
    .word 0x8f861900  # 8002a05c
    .word 0x0c0073a7  # 8002a060
    .word 0x02002021  # 8002a064
    .word 0x00408821  # 8002a068
    .word 0x06200011  # 8002a06c
    .word 0x2403fffc  # 8002a070
    .word 0x9785176a  # 8002a074
    .word 0x8f841890  # 8002a078
    .word 0x8f821900  # 8002a07c
    .word 0x24a50001  # 8002a080
    .word 0x00511023  # 8002a084
    .word 0xaf821900  # 8002a088
    .word 0x00911021  # 8002a08c
    .word 0x24420004  # 8002a090
    .word 0x00431024  # 8002a094
    .word 0xaf821890  # 8002a098
    .word 0xae640000  # 8002a09c
    .word 0xa785176a  # 8002a0a0
    .word 0x0c00a77d  # 8002a0a4
    .word 0x00000000  # 8002a0a8
    .word 0x0800a834  # 8002a0ac
    .word 0x001117c2  # 8002a0b0
    .word 0x3c048001  # 8002a0b4
    .word 0x24841c70  # 8002a0b8
    .word 0x02002821  # 8002a0bc
    .word 0x0c02135e  # 8002a0c0
    .word 0x02403021  # 8002a0c4
    .word 0x00111400  # 8002a0c8
    .word 0x00021403  # 8002a0cc
    .word 0x8fbf0020  # 8002a0d0
    .word 0x8fb3001c  # 8002a0d4
    .word 0x8fb20018  # 8002a0d8
    .word 0x8fb10014  # 8002a0dc
    .word 0x8fb00010  # 8002a0e0
    .word 0x27bd0028  # 8002a0e4
    .word 0x03e00008  # 8002a0e8
    .word 0x00000000  # 8002a0ec
