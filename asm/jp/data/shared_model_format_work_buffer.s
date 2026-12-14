.set noreorder
.set noat

.section .data.shared_model_format_work_buffer,"aw",@progbits
.balign 1
.globl shared_model_format_work_buffer
shared_model_format_work_buffer:
    .space 0x7f8, 0
    # 255 x 8-byte transformed/projected vertex work records.
    # model_render reads the POD vertex count as u8, writes one 8-byte-stride
    # record per vertex from 0x8009FC40, and therefore can address at most
    # 255 records. The first bytes are also reused by integer-format helpers.
