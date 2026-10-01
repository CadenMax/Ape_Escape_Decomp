#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s8 unk8;
    s8 unk9;
    u8 unkA;
    u8 unkB;
} Particle;

extern u16 D_800AE9D0_rand1;
extern Particle D_80141948_shellSparks[];

void SpecterFactory_AddSparks_8013FC70(u16 *pos, s32 count) {
    Particle *p;
    s32 i;
    u16 x, y, z;

    x = pos[0];
    y = pos[1];
    z = pos[2];

    for (i = 0x3F; i >= 0; i--) {
        p = &D_80141948_shellSparks[i];
        if (p->unkA == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unkA = ((D_800AE9D0_rand1 >> 8) & 0x1F) + 0x28;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->x = x + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->y = y - ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->z = z + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk8 = (s32)((D_800AE9D0_rand1 >> 8) - 0x80) / 4;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk6 = -((D_800AE9D0_rand1 >> 8) & 0x3F) - 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk9 = (s32)((D_800AE9D0_rand1 >> 8) - 0x80) / 4;
            if (--count == 0) {
                break;
            }
        }
    }
}
