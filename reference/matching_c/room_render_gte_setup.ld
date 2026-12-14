focal = 0x8009d308;
geom_screen = 0x8009e594;
matrix_view = 0x801014c8;
matrix_yaw = 0x80101838;
pitch = 0x8009e7b8;
rotmatrix = 0x8006e8ac;
set_translation = 0x8006e69c;
setbackcolor = 0x8006e85c;
setfognear = 0x8006e248;
yaw = 0x8009e826;
SECTIONS { .text 0x8002f7f4 : SUBALIGN(4) { *(.text.room_render_gte_setup) *(.text .text.*) } }
