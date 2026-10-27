// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801176F0_cdSyncCallback
#include "ctx.h"
#include "mini3_libcd.h"

// Declared as `s32 D_801176F0_cdSyncCallback` (mini3_libcd.h declares `CdlCB D_801176F0_cdSyncCallback`): the shipped
// code in this file needs it.
extern s32 D_801176F0_cdSyncCallback;

s32 CdSyncCallback_8010DFB4(s32 cb) {
    s32 old;

    old = D_801176F0_cdSyncCallback;
    D_801176F0_cdSyncCallback = cb;
    return old;
}
