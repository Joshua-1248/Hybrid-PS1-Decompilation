auto_trap_80054f74 = 0x80054f74;
game_rand16 = 0x80032dd4;
split_8003a9dc = 0x8003a9dc;
split_8003ab1c = 0x8003ab1c;
split_8003acc4 = 0x8003acc4;
xbuild_80066574 = 0x80066574;
xbuild_80066d98 = 0x80066d98;
SECTIONS { .text 0x8003b71c : SUBALIGN(4) { *(.text.split_8003b71c) *(.text .text.*) } }
