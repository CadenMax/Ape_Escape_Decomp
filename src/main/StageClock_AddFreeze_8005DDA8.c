#include "ctx.h"

extern s16 D_800B02A2_clockHold;

// Each unit holds the clock for 0x3C frames: 1.2 s on the PAL clock, which counts 50 per second
// (probably meant as seconds at 60 Hz).
void StageClock_AddFreeze_8005DDA8(s16 units) {
    D_800B02A2_clockHold += units * 0x3C;
}
