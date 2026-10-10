#include "ctx.h"

extern s16 D_800B02A2_clockHold;

// Each unit holds the clock for 0x3C VSyncs (StageClock_Tick counts the hold down once per VSync):
// 1.2 s on this PAL build's 50 Hz clock.
void StageClock_AddFreeze_8005DDA8(s16 units) {
    D_800B02A2_clockHold += units * 0x3C;
}
