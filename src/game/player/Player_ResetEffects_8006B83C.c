#include "ctx.h"
#include "effect.h"

extern WaterFx D_800BAE38_playerFx;
extern s32 D_800BAE30;

// Clears the player effect state D_800BAE38_playerFx (splash and drip timers, in-water flag, hurt-effect timer; hurtKind is left as it is) and D_800BAE30. Called by Effects_Init.
void Player_ResetEffects_8006B83C(void) {
    D_800BAE38_playerFx.splashTimer = 0;
    D_800BAE38_playerFx.dripTimer = 0;
    D_800BAE38_playerFx.inWater = 0;
    D_800BAE38_playerFx.hurtTimer = 0;
    D_800BAE30 = 0;
}
