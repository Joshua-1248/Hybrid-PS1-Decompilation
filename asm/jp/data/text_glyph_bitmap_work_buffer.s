.set noreorder
.set noat

.section .data.text_glyph_bitmap_work_buffer,"aw",@progbits
.balign 4
.globl text_glyph_bitmap_work_buffer
text_glyph_bitmap_work_buffer:
    .space 0x800, 0
    # First 0x800-byte glyph/text bitmap work buffer.
    # func_8004507C seeds pointer 0 with 0x800A5600 and uses +0x800 buffer stride.
    # auto_func_80045110 clears [buffer+0x780, buffer+0x800) explicitly.
