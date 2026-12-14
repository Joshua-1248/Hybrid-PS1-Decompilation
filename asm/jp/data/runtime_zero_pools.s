.set noreorder
.set noat

.section .data.trigger_runtime_pool,"aw",@progbits
.balign 4
.globl trigger_runtime_pool
trigger_runtime_pool:
    .space 15600, 0
    # 1300 x 0x0C HybridTriggerRuntime; trigger_alloc_entry + Triglim hard limit

.section .data.player_start_pool,"aw",@progbits
.balign 4
.globl player_start_pool
player_start_pool:
    .space 96, 0
    # 8 x 0x0C HybridPlayerStart; player-start runtime subsystem

.section .data.room_draw_order_offsets,"aw",@progbits
.balign 4
.globl room_draw_order_offsets
room_draw_order_offsets:
    .space 2048, 0
    # 1024 x u16 start offsets; load_level_map + room_get_draw_order_list

.section .data.room_draw_order_pool,"aw",@progbits
.balign 4
.globl room_draw_order_pool
room_draw_order_pool:
    .space 112640, 0
    # 0xDC00 x s16 = 56,320 draw-order entries; DRAWORDER POOL OVERRUN hard limit
