#include "ctx.h"

typedef struct Particle {
    s16 x;                              // position
    s16 y;                              // position
    s16 z;                              // position
    s16 vy;                             // y velocity (+3 per frame in the update)
    s8  vx;                             // x velocity
    s8  vz;                             // z velocity
    u8  life;                           // frames left, 0 = free slot
    u8  unkB;
} Particle;

extern u16 D_800AE9D0_rand1;
extern Particle D_80144858_shellShards[];

void TVTower_AddShards_80142080(u16 *pos, s32 count) {
    Particle *p;
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = pos[0];
    y = pos[1];
    z = pos[2];

    for (i = 0x3F; i >= 0; i--) {
        p = &D_80144858_shellShards[i];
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
            p->vx = ((s32)((D_800AE9D0_rand1 >> 8) - 0x80)) / 4;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vy = -((D_800AE9D0_rand1 >> 8) & 0x3F) - 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vz = ((s32)((D_800AE9D0_rand1 >> 8) - 0x80)) / 4;

            if (--count == 0) {
                break;
            }
        }
    }
}
