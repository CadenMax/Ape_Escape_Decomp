#include "ctx.h"
#include "mini3_libcd.h"

extern s32 D_801176F4_cdReadyCallback;

s32 CdReadyCallback_8010DFC8(s32 cb) {
    s32 old;

    old = D_801176F4_cdReadyCallback;
    D_801176F4_cdReadyCallback = cb;
    return old;
}
