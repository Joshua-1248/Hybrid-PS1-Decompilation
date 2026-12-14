.set noreorder
.set noat

.section .text.setfognear,"ax",@progbits
.balign 4

.globl SetFogNear
SetFogNear:
    .word 0x00041080  # 8006e248
    .word 0x00441021  # 8006e24c
    .word 0x00021180  # 8006e250
    .word 0x00021023  # 8006e254
    .word 0x0045001a  # 8006e258
    .word 0x14a00002  # 8006e25c
    .word 0x00000000  # 8006e260
    .word 0x0007000d  # 8006e264
    .word 0x2401ffff  # 8006e268
    .word 0x14a10004  # 8006e26c
    .word 0x3c018000  # 8006e270
    .word 0x14410002  # 8006e274
    .word 0x00000000  # 8006e278
    .word 0x0006000d  # 8006e27c
    .word 0x00002012  # 8006e280
    .word 0x27bdffe8  # 8006e284
    .word 0xafbf0010  # 8006e288
    .word 0x0c01ba11  # 8006e28c
    .word 0x00000000  # 8006e290
    .word 0x0c01ba14  # 8006e294
    .word 0x3c040140  # 8006e298
    .word 0x8fbf0010  # 8006e29c
    .word 0x27bd0018  # 8006e2a0
    .word 0x03e00008  # 8006e2a4
    .word 0x00000000  # 8006e2a8
