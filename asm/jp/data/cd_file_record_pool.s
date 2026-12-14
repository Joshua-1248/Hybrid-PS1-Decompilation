.set noreorder
.set noat

.section .data.cd_file_record_pool,"aw",@progbits
.balign 4
.globl cd_file_record_pool
cd_file_record_pool:
    .space 0x960, 0
    # 100 x 0x18-byte CdlFILE-compatible records.
    # func_8001BD04 computes index*24 from 0x8009EF30 and passes the
    # selected record directly to CdSearchFile.
    # auto_func_8001DD84 independently addresses (slot+72)*24 in this pool.
    # The next independently referenced object begins at 0x8009F890.
