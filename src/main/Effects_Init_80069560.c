#include "ctx.h"

typedef struct Unk800B99C0 {
    s8 unk0;
    s8 pad[0x33];
} Unk800B99C0;

extern Unk800B99C0 D_800B99C0_effects[100];
extern s8 D_800BAE10_effectNext;

extern void Effects_ClearPools_8006AA10(void);
extern void Player_ResetEffects_8006B83C(void);

void Effects_Init_80069560(void) {
    s32 i;
    Unk800B99C0 *p;

    i = 0x63;
    p = D_800B99C0_effects;
    do {
        p->unk0 = 0;
        i--;
        p++;
    } while (i >= 0);
    D_800BAE10_effectNext = 0;
    Effects_ClearPools_8006AA10();
    Player_ResetEffects_8006B83C();
}
