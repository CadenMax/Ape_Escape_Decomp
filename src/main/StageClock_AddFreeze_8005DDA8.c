#include "ctx.h"

extern s16 D_800B02A2_clockHold;

void StageClock_AddFreeze_8005DDA8(s16 arg0) {
    D_800B02A2_clockHold += arg0 * 0x3C;
}
