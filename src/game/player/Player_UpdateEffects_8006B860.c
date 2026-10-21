#include "ctx.h"

// Per-frame player effects (last pass of Effects_UpdatePools_8006AA58): Effect_UpdateLightColumn_8006B1C8, then while Game_PlayerInControl the water effects, the hurt effect and Effect_DrawWaterGlows_8006EFE8.
void Player_UpdateEffects_8006B860(void) {
    Effect_UpdateLightColumn_8006B1C8();

    if (Game_PlayerInControl_8005DCA8() != 0) {
        Player_UpdateWaterEffects_8006BA8C();
        Player_UpdateHurtEffect_8006C394();
        Effect_DrawWaterGlows_8006EFE8();
    }
}
