/*
 * Pass 27 Psy-Q SDK semantic reconstruction candidates.
 *
 * Reconstructed from the JP 5.877 assembly/call graph. Public Xeeynamo/psyz
 * SDK decompilation was used only to corroborate symbol identities and source
 * shape; this file is an independent reconstruction and is not copied from
 * that repository. These functions are NOT counted as exact C until their
 * generated code matches the retail JP instructions byte-for-byte.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef struct CdlLOC {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

typedef void (*CdCallback)(void);

typedef struct SpuMemBlock {
    u32 addr;
    u32 size;
} SpuMemBlock;

extern volatile s32 _spu_trans_mode;
extern volatile s32 _spu_transMode;
extern volatile s32 _spu_inTransfer;
extern volatile u16 _spu_tsa;
extern volatile u32 _spu_mem_mode_plus;
extern volatile u32 _spu_mem_mode_unitM;
extern volatile void *_spu_transferCallback;
extern volatile u32 _spu_EVdma;
extern volatile u32 _spu_rev_reserve_wa;
extern volatile u32 _spu_rev_offsetaddr;
extern volatile s32 _spu_AllocBlockNum;
extern volatile s32 _spu_AllocLastNum;
extern SpuMemBlock *_spu_memList;

extern s32 TestEvent(u32 event);
extern void _spu_gcSPU(void);
extern u32 _spu_FsetRXXa(s32 reg, u32 value);
extern void _spu_Fw(const u8 *src, u32 size);
extern u32 SpuWrite(const u8 *src, u32 size);

extern CdCallback CdSyncCallback(CdCallback cb);
extern s32 CdControlB(s32 command, const u8 *param, u8 *result);
extern s32 printf(const char *fmt, ...);

/* Sound-library globals used by the VAB body transfer path. */
extern u8 _svm_vab_used[];
extern u32 _svm_vab_start[];
extern u32 _svm_vab_total[];

s32 SpuSetTransferMode_candidate(s32 mode)
{
    s32 hw_mode = (mode == 1) ? 1 : 0;
    _spu_trans_mode = mode;
    _spu_transMode = hw_mode;
    return hw_mode;
}

u32 SpuSetTransferStartAddr_candidate(u32 addr)
{
    u32 unit;
    if ((addr - 0x1010u) > 0x7efe8u) {
        return 0;
    }
    unit = _spu_FsetRXXa(-1, addr);
    _spu_tsa = (u16)unit;
    return ((u32)(u16)unit) << _spu_mem_mode_plus;
}

u32 SpuWritePartly_candidate(const u8 *src, u32 size)
{
    u32 base;
    if (size > 0x7eff0u) {
        size = 0x7eff0u;
    }
    base = ((u32)_spu_tsa) << _spu_mem_mode_plus;
    _spu_Fw(src, size);
    _spu_tsa = (u16)_spu_FsetRXXa(-1, base + size);
    if (_spu_transferCallback == 0) {
        _spu_inTransfer = 0;
    }
    return size;
}

s32 SpuIsTransferCompleted_candidate(s32 wait)
{
    s32 done;
    if (_spu_trans_mode == 1 || _spu_inTransfer == 1) {
        return 1;
    }
    done = TestEvent(_spu_EVdma);
    if (wait == 1) {
        while (done == 0) {
            done = TestEvent(_spu_EVdma);
        }
        _spu_inTransfer = 1;
        return 1;
    }
    if (done == 1) {
        _spu_inTransfer = 1;
    }
    return done;
}

s16 SsVabTransCompleted_candidate(s16 wait)
{
    return (s16)SpuIsTransferCompleted_candidate((s32)wait);
}

s16 SsVabTransBody_candidate(u8 *src, s16 vab_id)
{
    u32 start;
    if (vab_id >= 0 && vab_id <= 16 && _svm_vab_used[vab_id] == 2) {
        start = _svm_vab_start[vab_id];
        SpuSetTransferMode_candidate(0);
        SpuSetTransferStartAddr_candidate(start);
        SpuWrite(src, _svm_vab_total[vab_id]);
        _svm_vab_used[vab_id] = 1;
        return vab_id;
    }
    _spu_inTransfer = 1;
    return -1;
}

/* CdlGetTN / CdlGetTD command values used by Psy-Q LIBCD. */
#define CDL_GETTN 19
#define CDL_GETTD 20

static s32 bcd_to_int(u8 v)
{
    return ((v >> 4) * 10) + (v & 15);
}

static u8 int_to_bcd(s32 v)
{
    return (u8)(((v / 10) << 4) + (v % 10));
}

s32 CdGetToc2_candidate(s32 selector, CdlLOC *loc)
{
    u8 param[4];
    u8 result[4];
    CdCallback old_cb;
    s32 first;
    s32 last;
    s32 i;
    s32 count;
    (void)selector;

    param[0] = 1;
    old_cb = CdSyncCallback((CdCallback)0);
    if (!CdControlB(CDL_GETTN, (const u8 *)0, result)) {
        goto fail;
    }

    first = bcd_to_int(result[1]);
    last = bcd_to_int(result[2]);

    param[0] = 0;
    if (!CdControlB(CDL_GETTD, param, result)) {
        goto fail;
    }
    loc[0].minute = result[1];
    loc[0].second = result[2];
    loc[0].sector = 0;

    i = 1;
    while (first <= last) {
        param[0] = int_to_bcd(first);
        if (!CdControlB(CDL_GETTD, param, result)) {
            goto fail;
        }
        loc[i].minute = result[1];
        loc[i].second = result[2];
        loc[i].sector = 0;
        ++i;
        ++first;
    }

    count = i - 1;
    CdSyncCallback(old_cb);
    return count;

fail:
    CdSyncCallback(old_cb);
    return 0;
}

s32 CdGetToc_candidate(CdlLOC *loc)
{
    return CdGetToc2_candidate(1, loc);
}
