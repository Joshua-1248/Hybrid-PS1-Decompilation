auto_func_80054590 = 0x80054590;
ecd_free = 0x80033b90;
ecd_init_by_type = 0x80017738;
iq_alloc_slot = 0x80039440;
libapi_printf = 0x80084d78;
xbuild_8002104c = 0x8002104c;
SECTIONS { .text 0x80033f80 : SUBALIGN(4) { *(.text.ecd_alloc) *(.text .text.*) } }
