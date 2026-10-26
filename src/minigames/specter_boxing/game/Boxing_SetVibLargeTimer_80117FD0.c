#include "ctx.h"
#include "boxing.h"

extern s16 D_80135E40_vibLargeTimer[2];

void Boxing_SetVibLargeTimer_80117FD0(s32 idx, s16 val) {
    D_80135E40_vibLargeTimer[idx & 1] = val;
}
