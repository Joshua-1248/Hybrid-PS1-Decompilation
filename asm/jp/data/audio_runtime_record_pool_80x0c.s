.set noreorder
.set noat

.section .data.audio_runtime_record_pool_80x0c,"aw",@progbits
.balign 4
.globl audio_runtime_record_pool_80x0c
audio_runtime_record_pool_80x0c:
    .space 0x3C0, 0
    # 80 x 0x0C-byte runtime audio records.
    # auto_func_80067C80 initializes exactly 80 records using a 12-byte
    # stride and writes -1 to field +2 of every record.
