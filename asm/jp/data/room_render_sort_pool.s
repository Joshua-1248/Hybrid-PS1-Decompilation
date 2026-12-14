.set noreorder
.set noat

.section .data.room_render_sort_pool,"aw",@progbits
.balign 4
.globl room_render_sort_pool
room_render_sort_pool:
    .space 0x400, 0
    # 128 x 8-byte room-render sort/work entries.
    # render_visible_room_geometry caps collection at 0x80 entries,
    # stores {pointer, distance} at base 0x800A05C0 with +8 stride,
    # and its sort pass uses 0x800A05C8 as the immediately following entry.
