#include "ctx.h"

extern s16 D_800B02A0;
extern s16 D_800B02A2;

s16 StageClock_Tick_8005DDD0(void) {
    if ((D_800B02A0 != 0) && (D_800B02A2 != 0)) {
        D_800B02A2 = D_800B02A2 - 1;
        return 0;
    }
    return D_800B02A0;
}
