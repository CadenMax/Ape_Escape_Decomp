#include "ctx.h"

extern s16 D_800B02A2_clockHold;

void StageClock_AddFreeze_8005DDA8(s16 seconds) {
    D_800B02A2_clockHold += seconds * 0x3C;
}
