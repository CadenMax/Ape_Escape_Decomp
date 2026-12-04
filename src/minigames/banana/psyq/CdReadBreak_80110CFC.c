// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80117A2C_cdReadState
#include "ctx.h"
#include "mini3_libcd.h"

// Declared as `CdReadState D_80117A2C_cdReadState` (mini3_libcd.h declares `volatile CdReadState
// D_80117A2C_cdReadState`): the shipped code in this file needs it.
extern CdReadState D_80117A2C_cdReadState;

// Psy-Q LIBCD cdread.obj: restores the saved sync/ready/data callbacks and issues CdControlF(CdlPause). Main's
// CdReadBreak at 0x80027D70 (tools/data/psyq_names.json) is a different, longer version (0x1A0 bytes against 0x94, with
// VSync wait loops); the v41 LIBCD cdread.o symbol table names it CdReadBreak too.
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
