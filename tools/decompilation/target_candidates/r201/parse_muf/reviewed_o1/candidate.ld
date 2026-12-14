auto_large_800285b4 = 0x800285b4;
getclut = 0x8006f158;
material_compute_tpage = 0x80047d7c;
parse_muf_fragment = 0x80055d30;
stream_read_u16le = 0x8004ce48;
stream_read_u8 = 0x8004cdf4;
xbuild_800490d4 = 0x800490d4;
SECTIONS { .text 0x80055f20 : SUBALIGN(4) { *(.text.parse_muf) *(.text .text.*) } }
