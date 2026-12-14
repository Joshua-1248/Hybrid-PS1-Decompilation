.set noreorder
.set noat

# Pass 22: zero-initialized runtime/static objects proven by recovered JP code.

.section .data.runtime_callback_slots_8_80097dd8,"aw",@progbits
.balign 1
.globl runtime_callback_slots_8_80097dd8
runtime_callback_slots_8_80097dd8:
    .fill 32,1,0
    # auto_func_8006e1f4 clears count=8 words from this exact base.

.section .data.evt_six_byte_state_table_8009e920,"aw",@progbits
.balign 1
.globl evt_six_byte_state_table_8009e920
evt_six_byte_state_table_8009e920:
    .fill 6,1,0
    # load_evt indexes this exact base with a signed loop bounded to six entries.

.section .data.menu_selection_value_table_5_8009d2f8,"aw",@progbits
.balign 1
.globl menu_selection_value_table_5_8009d2f8
menu_selection_value_table_5_8009d2f8:
    .fill 5,1,0
    # auto_static_8005c1d0 indexes this exact base with selection index 0..4.

.section .data.cd_path_work_prefix_8_8009fa44,"aw",@progbits
.balign 1
.globl cd_path_work_prefix_8_8009fa44
cd_path_work_prefix_8_8009fa44:
    .fill 8,1,0
    # auto_func_8001c8b4 explicitly copies bytes +0..+7 here; byte +8 at
    # 0x8009FA4C was already represented as code_xref_global_8009fa4c.
