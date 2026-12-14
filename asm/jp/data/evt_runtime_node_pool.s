.set noreorder
.set noat

.section .data.evt_runtime_node_pool,"aw",@progbits
.balign 4
.globl evt_runtime_node_pool
evt_runtime_node_pool:
    .space 0xB40, 0
    # 360 x 8-byte runtime event/list nodes.
    # JP evt allocator at 0x8003A6FC checks index < 360,
    # computes index << 3, and bases the record at 0x800A48E8.
    # 0x800A48E8 + 360*8 == 0x800A5428 exactly.
