#include "ctx.h"

typedef struct {
    u8 active;                          // 0 = free slot
    u8 tick;                            // counts up each frame
    s16 limit;                          // leaf dies when y passes this
    SVECTOR pos;                        // position x, y, z
    s16 vx;                             // x velocity
    s16 vy;                             // y velocity
    s16 vz;                             // z velocity
    s16 unk12;
    s16 rotX;                           // rotation (rot.vx in DrawLeaves)
    s16 rotY;                           // rotation (rot.vy in DrawLeaves)
    s16 rotZ;                           // rotation (rot.vz in DrawLeaves)
    s16 unk1A;
    s16 drx;                            // per-frame rot.vx step
    s16 dry;                            // per-frame rot.vy step
    s16 drz;                            // per-frame rot.vz step
    s16 unk22;
} Particle;

extern u16 D_800AE9D0_rand1;
extern Particle D_80142860_type4ELeaves[];

void ZakoAI_Type4E_SpawnLeafBurst_8013E068(SVECTOR *pos, s16 limit) {
    Particle *p;
    s32 i;
    s32 count;
    s32 one;

    count = 20;
    i = 0;
    p = D_80142860_type4ELeaves;
    one = 1;

    for (; i < 0x40; i++, p++) {
        if (p->active == 0) {
            p->active = one;
            p->pos = *pos;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vx = (s16)(((s32)(D_800AE9D0_rand1 >> 8) - 0x80) / 8);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vy = (s16)((D_800AE9D0_rand1 >> 10) - 0x34);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vz = (s16)(((s32)(D_800AE9D0_rand1 >> 8) - 0x80) / 8);
            p->tick = 0;
            p->limit = limit;
            p->rotX = 0;
            p->rotY = 0;
            p->rotZ = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->drx = (s16)((D_800AE9D0_rand1 >> 8) + 0x40);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->dry = (s16)(D_800AE9D0_rand1 >> 8);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->drz = (s16)((D_800AE9D0_rand1 >> 8) + 0x40);
            count--;
            if (count == 0) {
                return;
            }
        }
    }
}
