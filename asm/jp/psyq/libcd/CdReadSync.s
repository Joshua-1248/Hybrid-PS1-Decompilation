.set noreorder
.set noat

.section .text.CdReadSync,"ax",@progbits
.balign 4

.globl CdReadSync
CdReadSync:
    .word 0x27bdffd8  # 80084bbc
    .word 0xafb20018  # 80084bc0
    .word 0x00809021  # 80084bc4
    .word 0xafb3001c  # 80084bc8
    .word 0x00a09821  # 80084bcc
    .word 0xafb10014  # 80084bd0
    .word 0x3c11800a  # 80084bd4
    .word 0x2631d024  # 80084bd8
    .word 0xafbf0020  # 80084bdc
    .word 0xafb00010  # 80084be0
    .word 0x0c01b547  # 80084be4
    .word 0x2404ffff  # 80084be8
    .word 0x8e230000  # 80084bec
    .word 0x00000000  # 80084bf0
    .word 0x246304b0  # 80084bf4
    .word 0x0062182a  # 80084bf8
    .word 0x14600013  # 80084bfc
    .word 0x2410ffff  # 80084c00
    .word 0x8e22fff8  # 80084c04
    .word 0x00000000  # 80084c08
    .word 0x04400009  # 80084c0c
    .word 0x00000000  # 80084c10
    .word 0x0c01b547  # 80084c14
    .word 0x2404ffff  # 80084c18
    .word 0x8e23fffc  # 80084c1c
    .word 0x00000000  # 80084c20
    .word 0x2463003c  # 80084c24
    .word 0x0062182a  # 80084c28
    .word 0x10600006  # 80084c2c
    .word 0x00000000  # 80084c30
    .word 0x0c021202  # 80084c34
    .word 0x24040001  # 80084c38
    .word 0x8e30ffe4  # 80084c3c
    .word 0x08021313  # 80084c40
    .word 0x00000000  # 80084c44
    .word 0x8e30fff8  # 80084c48
    .word 0x16400003  # 80084c4c
    .word 0x24040001  # 80084c50
    .word 0x1e00ffe3  # 80084c54
    .word 0x00000000  # 80084c58
    .word 0x0c02072e  # 80084c5c
    .word 0x02602821  # 80084c60
    .word 0x02001021  # 80084c64
    .word 0x8fbf0020  # 80084c68
    .word 0x8fb3001c  # 80084c6c
    .word 0x8fb20018  # 80084c70
    .word 0x8fb10014  # 80084c74
    .word 0x8fb00010  # 80084c78
    .word 0x27bd0028  # 80084c7c
    .word 0x03e00008  # 80084c80
    .word 0x00000000  # 80084c84
