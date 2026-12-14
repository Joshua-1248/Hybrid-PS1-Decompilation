.set noreorder
.set noat

.section .data.psyq_intr_runtime_zero_80096d14,"aw",@progbits
.balign 1
.globl psyq_intr_runtime_zero_80096d14
psyq_intr_runtime_zero_80096d14:
    .zero 0x2C
    # retail startIntr clears 0x41A words from 0x80096D10

.section .data.psyq_intr_runtime_zero_80096d48,"aw",@progbits
.balign 1
.globl psyq_intr_runtime_zero_80096d48
psyq_intr_runtime_zero_80096d48:
    .zero 0x1030
    # retail startIntr clears 0x41A words from 0x80096D10

.section .data.psyq_intr_callback_table_80097d78,"aw",@progbits
.balign 1
.globl psyq_intr_callback_table_80097d78
psyq_intr_callback_table_80097d78:
    .byte 0xf4,0x59,0x01,0x80,0x00,0x00,0x00,0x00,0x6c,0xdb,0x06,0x80,0xa8,0xd8,0x06,0x80
    .byte 0xc0,0xdc,0x06,0x80,0x00,0x00,0x00,0x00,0x6c,0xdd,0x06,0x80,0x10,0x6d,0x09,0x80
    # 32-byte callback record proven by LIBETC public wrapper member offsets
