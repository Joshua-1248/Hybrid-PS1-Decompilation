.set noreorder
.set noat

.section .text.storeimage,"ax",@progbits
.balign 4

.globl StoreImage
StoreImage:
    .word 0x27bdffe0  # 8006fff8
    .word 0xafb00010  # 8006fffc
    .word 0x00808021  # 80070000
    .word 0xafb10014  # 80070004
    .word 0x00a08821  # 80070008
    .word 0x3c048001  # 8007000c
    .word 0x24845c9c  # 80070010
    .word 0xafbf0018  # 80070014
    .word 0x0c01bf4f  # 80070018
    .word 0x02002821  # 8007001c
    .word 0x02002821  # 80070020
    .word 0x3c02800a  # 80070024
    .word 0x8c42c168  # 80070028
    .word 0x24060008  # 8007002c
    .word 0x8c44001c  # 80070030
    .word 0x8c420008  # 80070034
    .word 0x00000000  # 80070038
    .word 0x0040f809  # 8007003c
    .word 0x02203821  # 80070040
    .word 0x8fbf0018  # 80070044
    .word 0x8fb10014  # 80070048
    .word 0x8fb00010  # 8007004c
    .word 0x27bd0020  # 80070050
    .word 0x03e00008  # 80070054
    .word 0x00000000  # 80070058
