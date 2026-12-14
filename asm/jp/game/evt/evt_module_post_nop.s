.set noreorder
.set noat

.section .text.evt_module_post_nop,"ax",@progbits
.balign 4

.globl evt_unconditional_explicit_action
evt_unconditional_explicit_action:
    .word 0x27bdffe8  # 80041864
    .word 0xafb00010  # 80041868
    .word 0xafbf0014  # 8004186c
    .word 0x0c00fd1d  # 80041870
    .word 0x00808021  # 80041874
    .word 0x86040024  # 80041878
    .word 0x86050026  # 8004187c
    .word 0x8e060028  # 80041880
    .word 0x0c00f75a  # 80041884
    .word 0x00000000  # 80041888
    .word 0x8fbf0014  # 8004188c
    .word 0x8fb00010  # 80041890
    .word 0x27bd0018  # 80041894
    .word 0x03e00008  # 80041898
    .word 0x00000000  # 8004189c

.globl evt_if_easy
evt_if_easy:
    .word 0x27bdffe8  # 800418a0
    .word 0x3c02800a  # 800418a4
    .word 0x8442e764  # 800418a8
    .word 0x00801821  # 800418ac
    .word 0x14400006  # 800418b0
    .word 0xafbf0010  # 800418b4
    .word 0x84640024  # 800418b8
    .word 0x84650026  # 800418bc
    .word 0x8c660028  # 800418c0
    .word 0x0c00f75a  # 800418c4
    .word 0x00000000  # 800418c8
    .word 0x8fbf0010  # 800418cc
    .word 0x27bd0018  # 800418d0
    .word 0x03e00008  # 800418d4
    .word 0x00000000  # 800418d8

.globl evt_if_normal
evt_if_normal:
    .word 0x27bdffe8  # 800418dc
    .word 0x00803021  # 800418e0
    .word 0x3c03800a  # 800418e4
    .word 0x8463e764  # 800418e8
    .word 0x24020001  # 800418ec
    .word 0x14620006  # 800418f0
    .word 0xafbf0010  # 800418f4
    .word 0x84c40024  # 800418f8
    .word 0x84c50026  # 800418fc
    .word 0x8cc60028  # 80041900
    .word 0x0c00f75a  # 80041904
    .word 0x00000000  # 80041908
    .word 0x8fbf0010  # 8004190c
    .word 0x27bd0018  # 80041910
    .word 0x03e00008  # 80041914
    .word 0x00000000  # 80041918

.globl evt_if_hard
evt_if_hard:
    .word 0x27bdffe8  # 8004191c
    .word 0x00803021  # 80041920
    .word 0x3c03800a  # 80041924
    .word 0x8463e764  # 80041928
    .word 0x24020002  # 8004192c
    .word 0x14620006  # 80041930
    .word 0xafbf0010  # 80041934
    .word 0x84c40024  # 80041938
    .word 0x84c50026  # 8004193c
    .word 0x8cc60028  # 80041940
    .word 0x0c00f75a  # 80041944
    .word 0x00000000  # 80041948
    .word 0x8fbf0010  # 8004194c
    .word 0x27bd0018  # 80041950
    .word 0x03e00008  # 80041954
    .word 0x00000000  # 80041958

.globl evt_if_not_hard
evt_if_not_hard:
    .word 0x27bdffe8  # 8004195c
    .word 0x3c02800a  # 80041960
    .word 0x8442e764  # 80041964
    .word 0x00801821  # 80041968
    .word 0x28420002  # 8004196c
    .word 0x10400006  # 80041970
    .word 0xafbf0010  # 80041974
    .word 0x84640024  # 80041978
    .word 0x84650026  # 8004197c
    .word 0x8c660028  # 80041980
    .word 0x0c00f75a  # 80041984
    .word 0x00000000  # 80041988
    .word 0x8fbf0010  # 8004198c
    .word 0x27bd0018  # 80041990
    .word 0x03e00008  # 80041994
    .word 0x00000000  # 80041998

.globl evt_if_not_easy
evt_if_not_easy:
    .word 0x27bdffe8  # 8004199c
    .word 0x3c02800a  # 800419a0
    .word 0x8442e764  # 800419a4
    .word 0x00801821  # 800419a8
    .word 0x18400006  # 800419ac
    .word 0xafbf0010  # 800419b0
    .word 0x84640024  # 800419b4
    .word 0x84650026  # 800419b8
    .word 0x8c660028  # 800419bc
    .word 0x0c00f75a  # 800419c0
    .word 0x00000000  # 800419c4
    .word 0x8fbf0010  # 800419c8
    .word 0x27bd0018  # 800419cc
    .word 0x03e00008  # 800419d0
    .word 0x00000000  # 800419d4

.globl evt_guarded_once_action
evt_guarded_once_action:
    .word 0x3c028015  # 800419d8
    .word 0x8c426e48  # 800419dc
    .word 0x27bdffe8  # 800419e0
    .word 0xafb00010  # 800419e4
    .word 0x00808021  # 800419e8
    .word 0x1040000e  # 800419ec
    .word 0xafbf0014  # 800419f0
    .word 0x8203000d  # 800419f4
    .word 0x3c02800a  # 800419f8
    .word 0x2442e91e  # 800419fc
    .word 0x00431023  # 80041a00
    .word 0x90420000  # 80041a04
    .word 0x3c03800e  # 80041a08
    .word 0x2463bed0  # 80041a0c
    .word 0x00021040  # 80041a10
    .word 0x00431821  # 80041a14
    .word 0x84620000  # 80041a18
    .word 0x00000000  # 80041a1c
    .word 0x1040000c  # 80041a20
    .word 0x24020001  # 80041a24
    .word 0x2404001e  # 80041a28
    .word 0x00002821  # 80041a2c
    .word 0x0c00dde7  # 80041a30
    .word 0x24060002  # 80041a34
    .word 0x92030000  # 80041a38
    .word 0x00000000  # 80041a3c
    .word 0x30620020  # 80041a40
    .word 0x10400009  # 80041a44
    .word 0x306200ef  # 80041a48
    .word 0x0801069b  # 80041a4c
    .word 0xa2020000  # 80041a50
    .word 0xa4620000  # 80041a54
    .word 0x86040024  # 80041a58
    .word 0x86050026  # 80041a5c
    .word 0x8e060028  # 80041a60
    .word 0x0c00f75a  # 80041a64
    .word 0x00000000  # 80041a68
    .word 0x8fbf0014  # 80041a6c
    .word 0x8fb00010  # 80041a70
    .word 0x27bd0018  # 80041a74
    .word 0x03e00008  # 80041a78
    .word 0x00000000  # 80041a7c
