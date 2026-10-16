#include "ctx.h"

extern s16 D_800F4E88_hudOxygen;
extern s16 D_800F52A4_swimBoostTimer;

// Player action 30: fills the oxygen meter (HudPanels.oxygen = 600) and clears the swim boost timer.
void PlayerAct_ResetOxygen_80066640(void) {
    D_800F4E88_hudOxygen = 0x258;
    D_800F52A4_swimBoostTimer = 0;
}
