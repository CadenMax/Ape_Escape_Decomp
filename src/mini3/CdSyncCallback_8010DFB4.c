#include "ctx.h"

extern s32 D_801176F0_cdSyncCallback;

s32 CdSyncCallback_8010DFB4(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_801176F0_cdSyncCallback;
    D_801176F0_cdSyncCallback = arg0;
    return temp_v0;
}
