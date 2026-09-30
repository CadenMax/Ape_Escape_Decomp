#include "ctx.h"

extern s32 D_801176F4_cdReadyCallback;

s32 CdReadyCallback_8010DFC8(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_801176F4_cdReadyCallback;
    D_801176F4_cdReadyCallback = arg0;
    return temp_v0;
}
