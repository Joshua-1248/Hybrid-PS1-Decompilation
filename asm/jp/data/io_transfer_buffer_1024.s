.set noreorder
.set noat

.section .data.io_transfer_buffer_1024,"aw",@progbits
.balign 4
.globl io_transfer_buffer_1024
io_transfer_buffer_1024:
    .space 0x400, 0
    # 1024-byte asynchronous transfer work buffer.
    # auto_func_8007CD18 caps each chunk at 0x400, passes this exact base
    # and chunk length to auto_func_800747F8, then advances by 0x400.
