auto_func_8004cf20 = 0x8004cf20;
auto_large_800285b4 = 0x800285b4;
libapi_printf = 0x80084d78;
stream_read_le32_1 = 0x8004cecc;
stream_read_s16le = 0x8004ce10;
stream_read_s8 = 0x8004cdd8;
stream_read_u16le = 0x8004ce48;
stream_read_u8 = 0x8004cdf4;
SECTIONS { .text 0x800660b8 : SUBALIGN(4) { *(.text.load_level_map) *(.text .text.*) } }
