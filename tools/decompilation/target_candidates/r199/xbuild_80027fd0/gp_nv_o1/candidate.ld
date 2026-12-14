auto_leaf_8006e220 = 0x8006e220;
clearotagr = 0x800701d8;
drawotag = 0x800702d0;
drawsync = 0x8006fcd0;
putdispenv = 0x8007059c;
putdrawenv = 0x80070344;
resetgraph = 0x8006f810;
setdefdispenv = 0x8006f0e0;
setdefdrawenv = 0x8006f028;
setdispmask = 0x8006fc34;
vsync = 0x8006d51c;
SECTIONS { .text 0x80027fd0 : SUBALIGN(4) { *(.text.xbuild_80027fd0) *(.text .text.*) } }
