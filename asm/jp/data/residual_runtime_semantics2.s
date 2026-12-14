.set noreorder
.set noat

.section .data.send_pad_patch_words_4,"a",@progbits
.balign 1
.globl send_pad_patch_words_4
.globl code_xref_global_8006d3f8
send_pad_patch_words_4:
code_xref_global_8006d3f8:
    .byte 0x24,0x10,0x55,0x00
    .fill 12,1,0

.section .data.model_translation_vector_16,"aw",@progbits
.balign 1
.globl model_translation_vector_16
.globl code_xref_global_800a0490
model_translation_vector_16:
code_xref_global_800a0490:
    .fill 16,1,0

.section .data.model_matrix_work_a_32,"aw",@progbits
.balign 1
.globl model_matrix_work_a_32
model_matrix_work_a_32:
    .fill 32,1,0

.section .data.model_matrix_work_b_32,"aw",@progbits
.balign 1
.globl model_matrix_work_b_32
.globl code_xref_global_800a04c0
model_matrix_work_b_32:
code_xref_global_800a04c0:
    .fill 32,1,0

.section .data.model_matrix_work_c_32,"aw",@progbits
.balign 1
.globl model_matrix_work_c_32
model_matrix_work_c_32:
    .fill 32,1,0

.section .data.runtime_counter_800a5e08,"aw",@progbits
.balign 1
.globl runtime_counter_800a5e08
runtime_counter_800a5e08:
    .fill 4,1,0
