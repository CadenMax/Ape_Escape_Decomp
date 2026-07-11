#include "ctx.h"

extern s32 D_800B4F34[];

s32 func_80021ED4(s32 arg0) {
    s32 old = D_800B4F34[0];
    D_800B4F34[0] = arg0;
    return old;
}
