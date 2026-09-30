#include "ctx.h"

extern s16 D_800F4E88;
extern s16 D_800F52A4;

void PlayerAct_ResetAir_80066640(void) {
    D_800F4E88 = 0x258;
    D_800F52A4 = 0;
}
