#include "ctx.h"

typedef struct {
    s32 sectors;                        // sectors to read (CdRead arg, LIBCD.H)
    s32 buf;                            // destination buffer (CdRead arg, LIBCD.H)
    s32 addr;                           // where the next sector goes (buf + done * sector size)
    u8 padC[0x14 - 0xC];
    s32 remain;                         // sectors left; -1 = error (CdReadSync result)
    s32 lastTime;                       // VSync count at the last sector (retry after 60)
    s32 startTime;                      // VSync count at the start (fail after 0x4B0)
    s32 pos;                            // expected sector number (CdPosToInt of CdLastPos, +1 per sector)
    s32 oldSyncCb;                      // CdSyncCallback saved by CdRead, restored by CdReadBreak
    s32 oldReadyCb;                     // CdReadyCallback saved/restored
    s32 oldDataCb;                      // CdDataCallback saved/restored when readMode & 1
    s32 readMode;                       // CdReadMode value; & 1 = data callback used
} CdState;

extern CdState D_80117A2C_cdReadState;
extern void CdDataSync_8010E41C(s32);
extern s32 CdSyncCallback_8010DFB4(s32 cb);
extern s32 CdReadyCallback_8010DFC8(s32 cb);
extern void CdDataCallback_8010E3F8(s32);
extern s32 CdControlF_8010E118(u8 com, u8 *param);

// Psy-Q LIBCD cdread.obj: restores the saved sync/ready/data callbacks and issues CdControlF(CdlPause). Main's CdReadBreak at 0x80027D70 (tools/psyq_names.json) is a different, longer version (0x1A0 bytes against 0x94, with VSync wait loops); the v41 LIBCD cdread.o symbol table names it CdReadBreak too.
void CdReadBreak_80110CFC(void) {
    CdState *p;

    if (D_80117A2C_cdReadState.readMode & 1) {
        CdDataSync_8010E41C(0);
    }

    p = &D_80117A2C_cdReadState;
    p->remain = 0;

    do {
        CdSyncCallback_8010DFB4(D_80117A2C_cdReadState.oldSyncCb);
        CdReadyCallback_8010DFC8(D_80117A2C_cdReadState.oldReadyCb);
    } while (0);

    if (D_80117A2C_cdReadState.readMode & 1) {
        CdDataCallback_8010E3F8(p->oldDataCb);
    }

    CdControlF_8010E118(9, 0);
}
