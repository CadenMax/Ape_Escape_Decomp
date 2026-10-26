#include "ctx.h"
#include "mini3_libcd.h"

extern s32 D_801176F0_cdSyncCallback;

s32 CdSyncCallback_8010DFB4(s32 cb) {
    s32 old;

    old = D_801176F0_cdSyncCallback;
    D_801176F0_cdSyncCallback = cb;
    return old;
}
