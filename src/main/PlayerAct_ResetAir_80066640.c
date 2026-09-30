#include "ctx.h"

extern s16 D_800F4E88_hudAir;
extern s16 D_800F52A4_swimBoostTimer;

void PlayerAct_ResetAir_80066640(void) {
    D_800F4E88_hudAir = 0x258;
    D_800F52A4_swimBoostTimer = 0;
}
