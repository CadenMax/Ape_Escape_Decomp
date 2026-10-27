// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801404F4_rumbleLarge
#include "ctx.h"
#include "ski.h"

// Declared as `s16 D_801404F4_rumbleLarge` (ski.h declares `s16 D_801404F4_rumbleLarge[2]`): the shipped code in this
// file needs it.
extern s16 D_801404F4_rumbleLarge;

void Ski_SkipCountdown_80123660(void) {
    D_8014050A_countdown = 4;
}

void Ski_ClearRumble_80123670(void) {
    D_801404F0_rumbleSmall = 0;
    D_801404F4_rumbleLarge = 0;
    D_801404F2_rumbleSmallP2 = 0;
    D_801404F6_rumbleLargeP2 = 0;
}
