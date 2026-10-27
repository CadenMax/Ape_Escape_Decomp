#include "ctx.h"
#include "mini3_libcd.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s32 D_80117A28_cdReadCallback;

s32 CdReadCallback_80110F58(s32 cb) {
    s32 old;

    old = D_80117A28_cdReadCallback;
    D_80117A28_cdReadCallback = cb;
    return old;
}
