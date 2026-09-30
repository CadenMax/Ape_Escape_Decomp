#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x31];
} UnkPool;

extern u8 D_800BAE10;
extern UnkPool D_800B99C0_effects[];

UnkPool *Effect_Alloc_800695A8(void) {
    s32 i;

    for (i = 99; i >= 0; i--) {
        D_800BAE10++;
        if (D_800BAE10 >= 100) {
            D_800BAE10 = 0;
        }
        if (D_800B99C0_effects[D_800BAE10].unk0 == 0) {
            return &D_800B99C0_effects[D_800BAE10];
        }
    }
    for (i = 99; i >= 0; i--) {
        D_800BAE10++;
        if (D_800BAE10 >= 100) {
            D_800BAE10 = 0;
        }
        if (D_800B99C0_effects[D_800BAE10].unk2 == 0) {
            return &D_800B99C0_effects[D_800BAE10];
        }
    }
    return &D_800B99C0_effects[0];
}
