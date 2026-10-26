#include "ctx.h"
#include "mini3_libcd.h"

extern CdReadState D_80117A2C_cdReadState;
extern void CdDataSync_8010E41C(s32);
extern s32 CdSyncCallback_8010DFB4(s32 cb);
extern s32 CdReadyCallback_8010DFC8(s32 cb);
extern void CdDataCallback_8010E3F8(s32);
extern s32 CdControlF_8010E118(u8 com, u8 *param);

// Psy-Q LIBCD cdread.obj: restores the saved sync/ready/data callbacks and issues CdControlF(CdlPause). Main's CdReadBreak at 0x80027D70 (tools/psyq_names.json) is a different, longer version (0x1A0 bytes against 0x94, with VSync wait loops); the v41 LIBCD cdread.o symbol table names it CdReadBreak too.
void CdReadBreak_80110CFC(void) {
    CdReadState *p;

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
