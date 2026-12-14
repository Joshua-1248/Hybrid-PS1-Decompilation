edge_limit = 0x8001ffb0;
SECTIONS { .text 0x80020128 : SUBALIGN(4) { *(.text .text.*) } }
