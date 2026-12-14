.set noreorder
.set noat

.section .data.cd_toc_location_table,"aw",@progbits
.balign 1
.globl cd_toc_location_table
cd_toc_location_table:
    .space 0x190, 0
    # 100 x 4-byte CdlLOC-compatible TOC records.
    # Hybrid passes this base to its recovered CdGetToc2/CdGetToc path.
    # Psy-Q documents CdGetToc as accepting a location table for up to 100 tracks.
    # The next independent object begins at 0x8009FA20.
