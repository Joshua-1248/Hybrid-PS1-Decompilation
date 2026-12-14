camera_x = 0x8009e8c4;
camera_y = 0x8009e8c6;
camera_z = 0x8009e8ca;
cursor = 0x8009e888;
limit = 0x8009e860;
ot = 0x8009e78c;
SECTIONS { .text 0x8002e664 : SUBALIGN(4) { *(.text.gpu_emit_world_line) *(.text .text.*) } }
