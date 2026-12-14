.set noreorder
.set noat

# 64 x 8-byte zero-initialized runtime records.
# JP auto_trap_80062484 computes index<<3, bases at 0x800A5E88,
# stores u16 +0, u16 +2, u32 +4, and stops at index 0x40.
.section .data.level_runtime_link_records,"aw",@progbits
.balign 1
.globl level_runtime_link_records
level_runtime_link_records:
    .space 0x200
