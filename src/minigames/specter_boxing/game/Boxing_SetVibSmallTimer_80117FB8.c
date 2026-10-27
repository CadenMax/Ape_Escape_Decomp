#include "ctx.h"
#include "boxing.h"

void Boxing_SetVibSmallTimer_80117FB8(s32 idx, s16 val) {
    D_80135E38_vibSmallTimer[idx & 1] = val;
}
