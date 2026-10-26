#include "ctx.h"

extern s16 D_8014050A_countdown;
extern s16 D_801404F0_rumbleSmall;
extern s16 D_801404F4_rumbleLarge;
extern s16 D_801404F2_rumbleSmallP2;
extern s16 D_801404F6_rumbleLargeP2;

void Ski_SkipCountdown_80123660(void) {
    D_8014050A_countdown = 4;
}

void Ski_ClearRumble_80123670(void) {
    D_801404F0_rumbleSmall = 0;
    D_801404F4_rumbleLarge = 0;
    D_801404F2_rumbleSmallP2 = 0;
    D_801404F6_rumbleLargeP2 = 0;
}
