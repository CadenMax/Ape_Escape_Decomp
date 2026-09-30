#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x31];
} UnkPool;

extern u8 D_800BAE10_effectNext;
extern UnkPool D_800B99C0_effects[];

UnkPool *Effect_Alloc_800695A8(void) {
    s32 i;

    for (i = 99; i >= 0; i--) {
        D_800BAE10_effectNext++;
        if (D_800BAE10_effectNext >= 100) {
            D_800BAE10_effectNext = 0;
        }
        if (D_800B99C0_effects[D_800BAE10_effectNext].unk0 == 0) {
            return &D_800B99C0_effects[D_800BAE10_effectNext];
        }
    }
    for (i = 99; i >= 0; i--) {
        D_800BAE10_effectNext++;
        if (D_800BAE10_effectNext >= 100) {
            D_800BAE10_effectNext = 0;
        }
        if (D_800B99C0_effects[D_800BAE10_effectNext].unk2 == 0) {
            return &D_800B99C0_effects[D_800BAE10_effectNext];
        }
    }
    return &D_800B99C0_effects[0];
}
