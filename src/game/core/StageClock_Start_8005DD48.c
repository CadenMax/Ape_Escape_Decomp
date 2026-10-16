#include "ctx.h"

extern short D_800B02A0_clockRunning;

void StageClock_Start_8005DD48(void) {
    D_800B02A0_clockRunning = 1;
}
