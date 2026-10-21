#include "ctx.h"
#include "effect.h"

extern EffectParticle D_800B99C0_effects[100];
extern s8 D_800BAE10_effectNext;

extern void Effects_ClearPools_8006AA10(void);
extern void Player_ResetEffects_8006B83C(void);

void Effects_Init_80069560(void) {
    s32 i;
    EffectParticle *p;

    i = 0x63;
    p = D_800B99C0_effects;
    do {
        p->type = 0;
        i--;
        p++;
    } while (i >= 0);

    D_800BAE10_effectNext = 0;
    Effects_ClearPools_8006AA10();
    Player_ResetEffects_8006B83C();
}
