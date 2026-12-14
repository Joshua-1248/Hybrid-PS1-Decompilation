#ifndef HYBRID_PSYQ_LIBCD_H
#define HYBRID_PSYQ_LIBCD_H

#include "hybrid_types.h"

typedef struct CdlLOC {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

typedef void (*CdlCB)(u8 intr, u8 *result);

u8 CdStatus(void);
u8 CdMode(void);
u8 CdLastCom(void);
CdlLOC *CdLastPos(void);
s32 CdReset(s32 mode);
void CdFlush(void);
s32 CdSetDebug(s32 level);
const char *CdComstr(u8 com);
const char *CdIntstr(u8 intr);
s32 CdSync(s32 mode, u8 *result);
s32 CdReady(s32 mode, u8 *result);
CdlCB CdSyncCallback(CdlCB cb);
CdlCB CdReadyCallback(CdlCB cb);
s32 CdControl(u8 com, u8 *param, u8 *result);
s32 CdControlF(u8 com, u8 *param);
s32 CdControlB(u8 com, u8 *param, u8 *result);
s32 CdMix(void *vol);
s32 CdGetSector(void *dst, s32 words);
s32 CdGetSector2(void *dst, s32 words);
CdlCB CdDataCallback(CdlCB cb);
s32 CdDataSync(s32 mode);
CdlLOC *CdIntToPos(s32 i, CdlLOC *p);
s32 CdPosToInt(const CdlLOC *p);

#endif
