.set noreorder
.set noat

.section .data.highaddr_geometry_state_8009e85c,"aw",@progbits
.balign 1
.globl highaddr_geometry_state_8009e85c
highaddr_geometry_state_8009e85c:
    .fill 4,1,0
    # u32 state/counter directly loaded by three recovered high-address geometry paths

.section .data.libcd_response_buffers_3x8,"aw",@progbits
.balign 1
.globl libcd_response_buffers_3x8
libcd_response_buffers_3x8:
    .fill 24,1,0
    # three 8-byte CD response buffers; JP loops copy seven bytes at bases +0,+8,+16

.section .data.menu_runtime_config_52,"aw",@progbits
.balign 1
.globl menu_runtime_config_52
menu_runtime_config_52:
    .fill 52,1,0
    # 52-byte runtime configuration record; initializer writes through +0x32 and next object begins at +0x34
