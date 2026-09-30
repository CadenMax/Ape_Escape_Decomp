#include "ctx.h"

extern s32 D_80117A28_cdReadCallback;

s32 CdReadCallback_80110F58(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_80117A28_cdReadCallback;
    D_80117A28_cdReadCallback = arg0;
    return temp_v0;
}
