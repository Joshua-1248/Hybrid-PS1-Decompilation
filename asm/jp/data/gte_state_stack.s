.set noreorder
.set noat

.section .data.gte_state_stack,"aw",@progbits
.balign 4
.globl gte_state_stack
gte_state_stack:
    .space 0x280, 0
    # 20 x 0x20-byte saved GTE register-state entries.
    # auto_unusual_8006E44C checks byte offset < 640 and stores 32 bytes,
    # then increments the offset by 32. auto_unusual_8006E4EC pops by 32.
