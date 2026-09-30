#include "ctx.h"

extern short D_800B02A0_clockRunning;

void StageClock_Stop_8005DD58(void) {
    D_800B02A0_clockRunning = 0;
}
