.set noreorder
.set noat

.section .data.runtime_record_pool_8009e9b0,"aw",@progbits
.balign 4
.globl runtime_record_pool_8009e9b0
runtime_record_pool_8009e9b0:
    .space 1280, 0
    # 32 x 0x28-byte runtime records.
    # auto_static_8001a028 starts at 0x8009E9B0, advances by 0x28,
    # and stops after record index 0x20; 0x8009EEB0 is the following scalar.
