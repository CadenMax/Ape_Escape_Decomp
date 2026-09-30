#include "ctx.h"

extern s16 D_800BCF34[2];

void Boxing_SetVibSmallTimer_80117FB8(s32 idx, s16 val) {
    D_800BCF34[idx & 1] = val;
}
