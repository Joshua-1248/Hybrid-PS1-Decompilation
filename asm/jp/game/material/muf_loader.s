.set noreorder
.set noat

.section .text.muf_loader,"ax",@progbits
.balign 4

.globl muf_reset
muf_reset:
    .word 0x00002021  # 800471b8
    .word 0x3c038017  # 800471bc
    .word 0x24636220  # 800471c0
    .word 0x00041400  # 800471c4
    .word 0x00021403  # 800471c8
    .word 0x00431021  # 800471cc
    .word 0xa0400000  # 800471d0
    .word 0x24820001  # 800471d4
    .word 0x00402021  # 800471d8
    .word 0x00021400  # 800471dc
    .word 0x00021403  # 800471e0
    .word 0x284201a0  # 800471e4
    .word 0x1440fff7  # 800471e8
    .word 0x00041400  # 800471ec
    .word 0x00002021  # 800471f0
    .word 0x3c058010  # 800471f4
    .word 0x24a51d90  # 800471f8
    .word 0x00041400  # 800471fc
    .word 0x00021403  # 80047200
    .word 0x00021880  # 80047204
    .word 0x00621821  # 80047208
    .word 0x00031880  # 8004720c
    .word 0x00651821  # 80047210
    .word 0x24820001  # 80047214
    .word 0x00402021  # 80047218
    .word 0x00021400  # 8004721c
    .word 0x00021403  # 80047220
    .word 0x284202da  # 80047224
    .word 0x1440fff4  # 80047228
    .word 0xac600000  # 8004722c
    .word 0x03e00008  # 80047230
    .word 0x00000000  # 80047234

.globl load_muf
load_muf:
    .word 0x27bdffe8  # 80047238
    .word 0xafbf0010  # 8004723c
    .word 0x00002821  # 80047240
    .word 0x3c038017  # 80047244
    .word 0x24636220  # 80047248
    .word 0x00051400  # 8004724c
    .word 0x00021403  # 80047250
    .word 0x00431021  # 80047254
    .word 0xa0400000  # 80047258
    .word 0x24a20001  # 8004725c
    .word 0x00402821  # 80047260
    .word 0x00021400  # 80047264
    .word 0x00021403  # 80047268
    .word 0x284201a0  # 8004726c
    .word 0x1440fff7  # 80047270
    .word 0x00051400  # 80047274
    .word 0x00002821  # 80047278
    .word 0x3c068010  # 8004727c
    .word 0x24c61d90  # 80047280
    .word 0x00051400  # 80047284
    .word 0x00021403  # 80047288
    .word 0x00021880  # 8004728c
    .word 0x00621821  # 80047290
    .word 0x00031880  # 80047294
    .word 0x00661821  # 80047298
    .word 0x24a20001  # 8004729c
    .word 0x00402821  # 800472a0
    .word 0x00021400  # 800472a4
    .word 0x00021403  # 800472a8
    .word 0x284202da  # 800472ac
    .word 0x1440fff4  # 800472b0
    .word 0xac600000  # 800472b4
    .word 0x0c0133c8  # 800472b8
    .word 0x00000000  # 800472bc
    .word 0x14400003  # 800472c0
    .word 0x00402021  # 800472c4
    .word 0x08011cbb  # 800472c8
    .word 0x2402fffc  # 800472cc
    .word 0x0c0157c8  # 800472d0
    .word 0x24050001  # 800472d4
    .word 0x04400004  # 800472d8
    .word 0x2402fffe  # 800472dc
    .word 0x0c011b9f  # 800472e0
    .word 0x24040001  # 800472e4
    .word 0x00001021  # 800472e8
    .word 0x8fbf0010  # 800472ec
    .word 0x27bd0018  # 800472f0
    .word 0x03e00008  # 800472f4
    .word 0x00000000  # 800472f8
