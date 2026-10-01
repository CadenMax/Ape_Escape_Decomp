#include "ctx.h"

extern s16 D_800BCF3C_vibLargeTimer[2];

void Boxing_SetVibLargeTimer_80117FD0(s32 idx, s16 val) {
    D_800BCF3C_vibLargeTimer[idx & 1] = val;
}
