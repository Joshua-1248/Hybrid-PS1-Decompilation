.set noreorder
.set noat

.section .data.libcd_file_cache,"aw",@progbits
.balign 1
.globl libcd_file_cache
libcd_file_cache:
    .zero 0x600
    # 64 x 24-byte object(s): CdSearchFile/CdCacheFile: 64 iterations, 0x18-byte record stride

.section .data.libcd_directory_cache,"aw",@progbits
.balign 1
.globl libcd_directory_cache
libcd_directory_cache:
    .zero 0x1600
    # 128 x 44-byte object(s): CD_newmedia/CD_searchdir: 128 records, 0x2C-byte stride

.section .data.libcd_sector_buffer,"aw",@progbits
.balign 1
.globl libcd_sector_buffer
libcd_sector_buffer:
    .zero 0x800
    # 1 x 2048-byte object(s): CD_newmedia: 2048-byte media sector work buffer; upper bound 0x800DA570
