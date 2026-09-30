#include "ctx.h"
#include "effect.h"

extern WaterFx D_800BAE38_waterFx;
extern s32 D_800BAE30;

// // Clears the player effect state D_800BAE38_waterFx (splash counters, in-water flag, hurt-effect kind/timer) and D_800BAE30. Called by Effects_Init.
void Player_ResetEffects_8006B83C(void) {
    D_800BAE38_waterFx.splashTimer = 0;
    D_800BAE38_waterFx.dripTimer = 0;
    D_800BAE38_waterFx.inWater = 0;
    D_800BAE38_waterFx.hurtTimer = 0;
    D_800BAE30 = 0;
}
