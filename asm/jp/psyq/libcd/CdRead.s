.set noreorder
.set noat

.section .text.CdRead,"ax",@progbits
.balign 4

.globl CdRead
CdRead:
    .word 0x27bdffe8  # 80084ab8
    .word 0x3c01800a  # 80084abc
    .word 0xac26d014  # 80084ac0
    .word 0x3c02800a  # 80084ac4
    .word 0x8c42d014  # 80084ac8
    .word 0x00803821  # 80084acc
    .word 0x30430030  # 80084ad0
    .word 0x10600006  # 80084ad4
    .word 0xafbf0010  # 80084ad8
    .word 0x24020020  # 80084adc
    .word 0x10620004  # 80084ae0
    .word 0x24020249  # 80084ae4
    .word 0x080212bd  # 80084ae8
    .word 0x24020246  # 80084aec
    .word 0x24020200  # 80084af0
    .word 0x3c01800a  # 80084af4
    .word 0xac22d018  # 80084af8
    .word 0x3c02800a  # 80084afc
    .word 0x8c42d014  # 80084b00
    .word 0x00002021  # 80084b04
    .word 0x34420020  # 80084b08
    .word 0x3c01800a  # 80084b0c
    .word 0xac22d014  # 80084b10
    .word 0x3c02800a  # 80084b14
    .word 0x2442d008  # 80084b18
    .word 0x3c01800a  # 80084b1c
    .word 0xac25d00c  # 80084b20
    .word 0xac470000  # 80084b24
    .word 0x0c020736  # 80084b28
    .word 0x00000000  # 80084b2c
    .word 0x00002021  # 80084b30
    .word 0x3c01800a  # 80084b34
    .word 0xac22d02c  # 80084b38
    .word 0x0c02073c  # 80084b3c
    .word 0x00000000  # 80084b40
    .word 0x3c01800a  # 80084b44
    .word 0xac22d030  # 80084b48
    .word 0x3c02800a  # 80084b4c
    .word 0x8c42d038  # 80084b50
    .word 0x00000000  # 80084b54
    .word 0x30420001  # 80084b58
    .word 0x10400005  # 80084b5c
    .word 0x00000000  # 80084b60
    .word 0x0c020844  # 80084b64
    .word 0x00002021  # 80084b68
    .word 0x3c01800a  # 80084b6c
    .word 0xac22d034  # 80084b70
    .word 0x0c01b547  # 80084b74
    .word 0x2404ffff  # 80084b78
    .word 0x3c01800a  # 80084b7c
    .word 0xac22d024  # 80084b80
    .word 0x0c0206d3  # 80084b84
    .word 0x00000000  # 80084b88
    .word 0x304200e0  # 80084b8c
    .word 0x10400004  # 80084b90
    .word 0x24040009  # 80084b94
    .word 0x00002821  # 80084b98
    .word 0x0c0207db  # 80084b9c
    .word 0x00003021  # 80084ba0
    .word 0x0c021202  # 80084ba4
    .word 0x00002021  # 80084ba8
    .word 0x8fbf0010  # 80084bac
    .word 0x0002102a  # 80084bb0
    .word 0x03e00008  # 80084bb4
    .word 0x27bd0018  # 80084bb8
