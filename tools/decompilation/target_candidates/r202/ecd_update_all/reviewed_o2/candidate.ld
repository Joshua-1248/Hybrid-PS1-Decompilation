auto_func_8009d834 = 0x8009d834;
auto_func_8009d874 = 0x8009d874;
ecd_free = 0x80033b90;
ecd_pool_maintenance = 0x80033c98;
ecd_relink_room = 0x80034d54;
ecd_update_by_type = 0x800165b4;
entity_script_interpreter = 0x80018018;
libapi_printf = 0x80084d78;
split_8003352c = 0x8003352c;
split_80033dd0 = 0x80033dd0;
xbuild_8002065c = 0x8002065c;
xbuild_80064090 = 0x80064090;
xbuild_8006990c = 0x8006990c;
SECTIONS { .text 0x8003466c : SUBALIGN(4) { *(.text.ecd_update_all) *(.text .text.*) } }
