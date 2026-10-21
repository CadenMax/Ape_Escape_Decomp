#include "ctx.h"

extern s16 D_800B02A0_clockRunning;
extern s16 D_800B02A2_clockHold;

s16 StageClock_Tick_8005DDD0(void) {
    if ((D_800B02A0_clockRunning != 0) && (D_800B02A2_clockHold != 0)) {
        D_800B02A2_clockHold = D_800B02A2_clockHold - 1;
        return 0;
    }

    return D_800B02A0_clockRunning;
}
