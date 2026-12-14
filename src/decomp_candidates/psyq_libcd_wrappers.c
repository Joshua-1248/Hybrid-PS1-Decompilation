#include "hybrid_types.h"
#include "psyq_libcd.h"

/* Pass 26 semantic reconstruction of the public Psy-Q LIBCD wrapper cluster.
 * These candidates are intentionally not linked into the exact build until a
 * compatible historical GCC/ASPSX pipeline reproduces the retail objects.
 */
extern volatile u8 CD_status;
extern volatile u8 CD_mode;
extern volatile u8 CD_com;
extern CdlLOC CD_pos;
extern volatile s32 CD_debug;
extern CdlCB CD_cbsync;
extern CdlCB CD_cbready;
extern const char *CD_comstr_table[40];
extern const char *CD_intstr_table[7];
extern const char CD_none_string[];

extern s32 CD_initintr(void);
extern s32 CD_init(void);
extern s32 CD_flush(void);
extern s32 CD_sync(s32 mode, u8 *result);
extern s32 CD_ready(s32 mode, u8 *result);
extern s32 CD_vol(void *vol);
extern s32 CD_getsector(void *dst, s32 words);
extern s32 CD_getsector2(void *dst, s32 words);
extern s32 CD_datasync(s32 mode);
extern CdlCB DMACallback(s32 channel, CdlCB cb);

u8 CdStatus(void) { return CD_status; }
u8 CdMode(void) { return CD_mode; }
u8 CdLastCom(void) { return CD_com; }
CdlLOC *CdLastPos(void) { return &CD_pos; }

s32 CdReset(s32 mode)
{
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init() != 0) {
        return 0;
    }
    if (mode == 1 && CD_flush() != 0) {
        return 0;
    }
    return 1;
}

void CdFlush(void) { (void)CD_flush(); }

s32 CdSetDebug(s32 level)
{
    s32 old = CD_debug;
    CD_debug = level;
    return old;
}

const char *CdComstr(u8 com)
{
    return com < 28 ? CD_comstr_table[com] : CD_none_string;
}

const char *CdIntstr(u8 intr)
{
    return intr < 7 ? CD_intstr_table[intr] : CD_none_string;
}

s32 CdSync(s32 mode, u8 *result) { return CD_sync(mode, result); }
s32 CdReady(s32 mode, u8 *result) { return CD_ready(mode, result); }

CdlCB CdSyncCallback(CdlCB cb)
{
    CdlCB old = CD_cbsync;
    CD_cbsync = cb;
    return old;
}

CdlCB CdReadyCallback(CdlCB cb)
{
    CdlCB old = CD_cbready;
    CD_cbready = cb;
    return old;
}

s32 CdMix(void *vol)
{
    (void)CD_vol(vol);
    return 1;
}

s32 CdGetSector(void *dst, s32 words) { return CD_getsector(dst, words) == 0; }
s32 CdGetSector2(void *dst, s32 words) { return CD_getsector2(dst, words) == 0; }
CdlCB CdDataCallback(CdlCB cb) { return DMACallback(3, cb); }
s32 CdDataSync(s32 mode) { return CD_datasync(mode); }
