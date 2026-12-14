blue = 0x8009e84e;
cursor = 0x8009e888;
green = 0x8009e84d;
ot = 0x8009e78c;
SECTIONS { .text 0x8002fd7c : SUBALIGN(4) { *(.text.gpu_emit_clipped_poly_ft4) *(.text .text.*) } }
