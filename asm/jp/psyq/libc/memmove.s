.set noreorder
.set noat

.section .text.memmove,"ax",@progbits
.balign 4

.globl memmove
memmove:
    .word 0x0085102b  # 80085604
    .word 0x1440000e  # 80085608
    .word 0x00c01021  # 8008560c
    .word 0x18400015  # 80085610
    .word 0x24c6ffff  # 80085614
    .word 0x00c43821  # 80085618
    .word 0x00c52821  # 8008561c
    .word 0x90a20000  # 80085620
    .word 0x24a5ffff  # 80085624
    .word 0x00c01821  # 80085628
    .word 0x24c6ffff  # 8008562c
    .word 0xa0e20000  # 80085630
    .word 0x1c60fffa  # 80085634
    .word 0x24e7ffff  # 80085638
    .word 0x0802159a  # 8008563c
    .word 0x00000000  # 80085640
    .word 0x18400008  # 80085644
    .word 0x24c6ffff  # 80085648
    .word 0x90a20000  # 8008564c
    .word 0x24a50001  # 80085650
    .word 0x00c01821  # 80085654
    .word 0x24c6ffff  # 80085658
    .word 0xa0820000  # 8008565c
    .word 0x1c60fffa  # 80085660
    .word 0x24840001  # 80085664
    .word 0x03e00008  # 80085668
    .word 0x00801021  # 8008566c
