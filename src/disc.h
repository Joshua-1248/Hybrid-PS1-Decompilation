/* Disc image provider for the CD-ROM controller model.
 *
 * Two sources, in priority order:
 *   1. A raw BIN/CUE image of the original disc (exact original layout).
 *   2. An ISO9660 volume synthesised from the extracted bin/game/ tree, plus
 *      Red Book audio tracks from bin/music/NN-TrackNN.wav.
 *
 * The game locates every file through libcd CdSearchFile (path table and
 * directory records), so a synthesised volume exposes the same files under the
 * same names. Absolute sector numbers differ from the pressed disc; that only
 * matters for code that hard-codes sector positions, which libcd file lookup
 * does not. */
#ifndef HYBRID_PC_DISC_H
#define HYBRID_PC_DISC_H
#include <stdint.h>
#include <stdio.h>

#define DISC_SECTOR_RAW 2352u
#define DISC_PREGAP 150u /* MSF 00:02:00 = LBA 0 */
#define DISC_MAX_TRACKS 99

typedef struct DiscTrack {
    int audio;            /* 1 = Red Book CD-DA, 0 = data (Mode 2) */
    int missing;         /* absent extracted WAV; never substitute another track */
    uint32_t start;       /* first sector (LBA, index 01) */
    uint32_t length;      /* sectors */
    /* Raw image backing (BIN/CUE) */
    FILE *file;
    uint64_t file_offset; /* byte offset of `start` within file */
    /* WAV backing for synthesised audio tracks */
    uint64_t pcm_offset;  /* byte offset of PCM data in file */
    uint64_t pcm_bytes;
} DiscTrack;

typedef struct DiscExtent DiscExtent; /* synthesised file extent (disc.c) */

typedef struct Disc {
    int present;
    int synthesized;
    char description[512];
    int track_count;
    DiscTrack track[DISC_MAX_TRACKS + 1]; /* index 1..track_count */
    uint32_t lead_out;                    /* LBA of lead-out */
    /* Synthesised ISO9660 volume */
    uint8_t *meta;          /* sectors 0 .. meta_sectors-1 (2048 bytes each) */
    uint32_t meta_sectors;
    DiscExtent *extents;
    unsigned extent_count;
    unsigned files, directories;
    /* Cached raw ISO character XA extents, exclusive end. Not saved; rebuilt on mount. */
    uint32_t voice_start[4], voice_end[4];
} Disc;

/* Open the disc for a project root. Returns 1 on success; on failure, writes a
 * human-readable explanation into disc->description. */
int disc_open(Disc *disc, const char *project_root);
void disc_close(Disc *disc);
/* Fill a raw 2352-byte sector (sync, header, subheader, data) for LBA.
 * Audio tracks return 2352 bytes of little-endian stereo PCM. Returns 1 on
 * success, 0 if the LBA is outside the disc. */
int disc_read(Disc *disc, uint32_t lba, uint8_t out[DISC_SECTOR_RAW]);
/* Track number (1-based) that contains LBA, or 0 for lead-out/outside. */
int disc_track_of(const Disc *disc, uint32_t lba);
size_t disc_magic_sample(Disc *,unsigned,uint8_t *,size_t);
int disc_has_asset(const Disc *,const char *);
int disc_character_voice(const Disc *disc, uint32_t lba);
/* Reconstructed XA extent, exclusive end. Zero for normal/raw media. */
uint32_t disc_reconstructed_xa_end(const Disc *,uint32_t);
/* Resolve the whole-second position returned by GetTD for audio playback. */
uint32_t disc_play_position(const Disc *disc, uint32_t lba);
void lba_to_bcd_msf(uint32_t lba, uint8_t msf[3]); /* includes the 150-sector offset */
uint8_t to_bcd(unsigned v);
unsigned from_bcd(uint8_t v);
#endif
