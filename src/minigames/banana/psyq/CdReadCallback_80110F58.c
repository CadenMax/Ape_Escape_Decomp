#include "ctx.h"
#include "mini3_libcd.h"

extern s32 D_80117A28_cdReadCallback;

s32 CdReadCallback_80110F58(s32 cb) {
    s32 old;

    old = D_80117A28_cdReadCallback;
    D_80117A28_cdReadCallback = cb;
    return old;
}
