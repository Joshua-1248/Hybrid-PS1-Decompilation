.set noreorder
.set noat

.section .data.musak_sample_header_buffer,"aw",@progbits
.balign 1
.globl musak_sample_header_buffer
musak_sample_header_buffer:
    .zero 0x2710
    # cd_load_file at 0x80067844: buffer 0x800C22C8, max 0x2710; .VH / MUSAK SAMPLE HEADER

.section .data.musak_sample_bank_handle,"aw",@progbits
.balign 1
.globl musak_sample_bank_handle
musak_sample_bank_handle:
    .zero 0x4
    # loader result word used adjacent to MUSAK buffers

.section .data.musak_sample_data_buffer,"aw",@progbits
.balign 1
.globl musak_sample_data_buffer
musak_sample_data_buffer:
    .zero 0x9470
    # cd_load_file at 0x80067984: buffer 0x800C49DC, max 0x9470; .VB / MUSAK SAMPLE DATA

.section .data.sfx_sample_header_buffer,"aw",@progbits
.balign 1
.globl sfx_sample_header_buffer
sfx_sample_header_buffer:
    .zero 0x9858
    # loader at 0x80067E14: buffer 0x800CDEFC, max 0x9858; SFX SAMPLE HEADER/DATA path

.section .data.sfx_sample_bank_handle,"aw",@progbits
.balign 1
.globl sfx_sample_bank_handle
sfx_sample_bank_handle:
    .zero 0x4
    # loader result word adjacent to SFX sample buffer
