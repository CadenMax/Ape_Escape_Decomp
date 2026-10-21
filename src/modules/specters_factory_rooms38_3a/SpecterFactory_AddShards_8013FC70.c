#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 vy;                             // y velocity
    s8 vx;                              // x velocity
    s8 vz;                              // z velocity
    u8 life;                            // frames left; 0 = free slot
    u8 unkB;
} Particle;

extern u16 D_800AE9D0_rand1;
extern Particle D_80141948_shellShards[];

void SpecterFactory_AddShards_8013FC70(u16 *pos, s32 count) {
    Particle *p;
    s32 i;
    u16 x, y, z;

    x = pos[0];
    y = pos[1];
    z = pos[2];

    for (i = 0x3F; i >= 0; i--) {
        p = &D_80141948_shellShards[i];
        if (p->life == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->life = ((D_800AE9D0_rand1 >> 8) & 0x1F) + 0x28;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->x = x + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->y = y - ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->z = z + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vx = (s32)((D_800AE9D0_rand1 >> 8) - 0x80) / 4;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vy = -((D_800AE9D0_rand1 >> 8) & 0x3F) - 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vz = (s32)((D_800AE9D0_rand1 >> 8) - 0x80) / 4;

            if (--count == 0) {
                break;
            }
        }
    }
}
