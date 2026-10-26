// mini3_libcd.h: MINI3.EXE's copy of Psy-Q LIBCD's CdRead state, shared by the library functions under
// src/minigames/banana/psyq (MINI3 links the library as code built from the dump, not from Sony's objects).
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef MINI3_LIBCD_H
#define MINI3_LIBCD_H
#include "libcd.h"

// The state of one CdRead (D_80117A2C_cdReadState): CdRead_80110D90 fills it, LibCd_cd_read_retry_80110B0C (re)starts
// the read, the sector callbacks count it down, CdReadSync_80110E90 / CdReadBreak_80110CFC end it.
typedef struct CdReadState {
    s32 sectors;            // 0x00 sectors to read (CdRead's sectors argument)
    s32 buf;                // 0x04 destination buffer (CdRead's buf argument)
    s32 addr;               // 0x08 where the next sector goes (buf + done * sector size)
    s32 mode;               // 0x0C CD mode byte (CdRead's mode argument); sent with CdlSetmode
    s32 sectorWords;        // 0x10 words per sector: 0x200 / 0x249 / 0x246 by mode & 0x30
    s32 remain;             // 0x14 sectors left; -1 = error (CdReadSync result)
    s32 lastTime;           // 0x18 VSync count at the last sector (retry after 60)
    s32 startTime;          // 0x1C VSync count at the start (fail after 0x4B0)
    s32 pos;                // 0x20 expected sector number (CdPosToInt of CdLastPos, +1 per sector)
    s32 oldSyncCb;          // 0x24 CdSyncCallback saved by CdRead, restored by CdReadBreak
    s32 oldReadyCb;         // 0x28 CdReadyCallback saved / restored
    s32 oldDataCb;          // 0x2C CdDataCallback saved / restored when readMode & 1
    s32 readMode;           // 0x30 CdReadMode value; & 1 = data callback used
} CdReadState;

#ifndef DECLARES_CdMode_8010DE40
extern u8 CdMode_8010DE40(void);
#endif
extern void *CdLastPos_8010DE60(void);
extern s32 CdReady_8010DF94(s32 mode, u8 *result);
extern s32 CdSyncCallback_8010DFB4(s32 cb);
extern s32 CdReadyCallback_8010DFC8(s32 cb);
extern s32 CdControl_8010DFDC(u8 com, u8 *param, u8 *result);
#ifndef DECLARES_CdDataCallback_8010E3F8
extern void CdDataCallback_8010E3F8(s32 cb);
#endif
extern s32 CdDataSync_8010E41C(s32 mode);
extern s32 CdPosToInt_8010E540(CdlLOC *pos);
#ifndef DECLARES_CD_vol_8010F470
extern s32 CD_vol_8010F470(u8 *vol);
#endif
extern void CD_flush_8010F4F8(void);
extern s32 CD_getsector_8010FA50(u32 madr, u32 size);
extern s32 CD_getsector2_8010FB50(s32 addr, s32 size);
extern s32 CdRead_80110D90(s32 sectors, s32 buf, s32 mode);
extern s32 CdReadCallback_80110F58(s32 cb);

#endif // MINI3_LIBCD_H
