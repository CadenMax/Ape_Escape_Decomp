#include "ctx.h"
#include "effect.h"

extern u8 D_800BAE10_effectNext;
extern EffectParticle D_800B99C0_effects[];

EffectParticle *Effect_Alloc_800695A8(void) {
    s32 i;

    for (i = 99; i >= 0; i--) {
        D_800BAE10_effectNext++;
        if (D_800BAE10_effectNext >= 100) {
            D_800BAE10_effectNext = 0;
        }

        if (D_800B99C0_effects[D_800BAE10_effectNext].type == 0) {
            return &D_800B99C0_effects[D_800BAE10_effectNext];
        }
    }

    for (i = 99; i >= 0; i--) {
        D_800BAE10_effectNext++;
        if (D_800BAE10_effectNext >= 100) {
            D_800BAE10_effectNext = 0;
        }

        if (D_800B99C0_effects[D_800BAE10_effectNext].noEvict == 0) {
            return &D_800B99C0_effects[D_800BAE10_effectNext];
        }
    }

    return &D_800B99C0_effects[0];
}
