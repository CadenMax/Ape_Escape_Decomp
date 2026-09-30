#include "ctx.h"

extern s16 D_800BCFD2_countdown;
extern s16 D_800BCFB8_rumbleSmall;
extern s16 D_800BCFBC_rumbleLarge;
extern s16 D_800BCFBA_rumbleSmallP2;
extern s16 D_800BCFBE_rumbleLargeP2;

void Ski_SkipCountdown_80123660(void) {
    D_800BCFD2_countdown = 4;
}

void func_80123670(void) {
    D_800BCFB8_rumbleSmall = 0;
    D_800BCFBC_rumbleLarge = 0;
    D_800BCFBA_rumbleSmallP2 = 0;
    D_800BCFBE_rumbleLargeP2 = 0;
}
