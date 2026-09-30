#include "ctx.h"

typedef struct Particle {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s8  unk8;
    s8  unk9;
    u8  unkA;
    u8  unkB;
} Particle;

extern u16 D_800AE9D0_rand1;
extern Particle D_80144858_shellSparks[];

void TVTower_AddSparks_80142080(u16 *arg0, s32 arg1) {
    Particle *p;
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = arg0[0];
    y = arg0[1];
    z = arg0[2];

    for (i = 0x3F; i >= 0; i--) {
        p = &D_80144858_shellSparks[i];
        if (p->unkA == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unkA = ((D_800AE9D0_rand1 >> 8) & 0x1F) + 0x28;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk0 = x + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk2 = y - ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk4 = z + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk8 = ((s32)((D_800AE9D0_rand1 >> 8) - 0x80)) / 4;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk6 = -((D_800AE9D0_rand1 >> 8) & 0x3F) - 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk9 = ((s32)((D_800AE9D0_rand1 >> 8) - 0x80)) / 4;
            if (--arg1 == 0) {
                break;
            }
        }
    }
}
