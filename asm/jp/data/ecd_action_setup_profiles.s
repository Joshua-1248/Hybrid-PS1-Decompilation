.set noreorder
.set noat

.section .data.ecd_action_setup_profiles,"a",@progbits
.balign 4
.globl ecd_action_setup_profiles
ecd_action_setup_profiles:
    # profile 00 @ 0x8008B504: action=0 flags=0x05
    .word 0x00000500, 0x00000000, 0x8008736C, 0x00000000
    # profile 01 @ 0x8008B514: action=1 flags=0x1F
    .word 0x003F1F01, 0x08000010, 0x8008733C, 0x00000000
    # profile 02 @ 0x8008B524: action=2 flags=0x3F
    .word 0x007F3F02, 0x05000020, 0x8008733C, 0x8004D06C
    # profile 03 @ 0x8008B534: action=3 flags=0x09
    .word 0x00000903, 0x00000000, 0x8008733C, 0x00000000
    # profile 04 @ 0x8008B544: action=4 flags=0x0F
    .word 0x00000F04, 0x0000003C, 0x8008733C, 0x00000000
    # profile 05 @ 0x8008B554: action=5 flags=0x2F
    .word 0x00002F05, 0x0000003C, 0x8008733C, 0x8004D0E0
    # profile 06 @ 0x8008B564: action=6 flags=0x2F
    .word 0x00002F06, 0x08000064, 0x80087348, 0x8004D190
    # profile 07 @ 0x8008B574: action=7 flags=0x3F
    .word 0x007F3F07, 0x05000020, 0x8008733C, 0x8004D06C
    # profile 08 @ 0x8008B584: action=8 flags=0x09
    .word 0x00000908, 0x00000000, 0x8008733C, 0x00000000
    # profile 09 @ 0x8008B594: action=9 flags=0x0F
    .word 0x00000F09, 0xF800001E, 0x8008733C, 0x00000000
    # profile 10 @ 0x8008B5A4: action=10 flags=0x1F
    .word 0x001F1F0A, 0xF8000020, 0x8008733C, 0x00000000
    # profile 11 @ 0x8008B5B4: action=11 flags=0x09
    .word 0x0000090B, 0x00000000, 0x8008733C, 0x00000000
    # profile 12 @ 0x8008B5C4: action=12 flags=0x3F
    .word 0x000F3F0C, 0x0500001E, 0x8008733C, 0x8004D06C
    # profile 13 @ 0x8008B5D4: action=13 flags=0x1F
    .word 0x003F1F0D, 0x08000010, 0x8008733C, 0x00000000
    # profile 14 @ 0x8008B5E4: action=14 flags=0x0F
    .word 0x00000F0E, 0x00000020, 0x8008733C, 0x00000000
    # profile 15 @ 0x8008B5F4: action=15 flags=0x0D
    .word 0x00000D0F, 0x08000000, 0x8008733C, 0x00000000

.section .data.ecd_aux_u16_table_13x8,"a",@progbits
.balign 2
.globl ecd_aux_u16_table_13x8
ecd_aux_u16_table_13x8:
    # row 00 @ 0x8008B604; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 01 @ 0x8008B614; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 02 @ 0x8008B624; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 03 @ 0x8008B634; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 04 @ 0x8008B644; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 05 @ 0x8008B654; semantic consumer unresolved
    .hword 18, 19, 20, 21, 22, 23, 24, 25
    # row 06 @ 0x8008B664; semantic consumer unresolved
    .hword 34, 35, 36, 37, 38, 39, 40, 41
    # row 07 @ 0x8008B674; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 08 @ 0x8008B684; semantic consumer unresolved
    .hword 26, 27, 28, 29, 30, 31, 32, 33
    # row 09 @ 0x8008B694; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 10 @ 0x8008B6A4; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 11 @ 0x8008B6B4; semantic consumer unresolved
    .hword 10, 11, 12, 13, 14, 15, 16, 17
    # row 12 @ 0x8008B6C4; semantic consumer unresolved
    .hword 23, 24, 25, 26, 27, 28, 29, 30
