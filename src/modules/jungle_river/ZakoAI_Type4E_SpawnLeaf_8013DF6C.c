#include "ctx.h"

typedef struct {
    u8 active;                          // 0 = free slot
    u8 tick;                            // counts up each frame
    s16 limit;                          // leaf dies when y passes this
    SVECTOR pos;                        // position x, y, z
    SVECTOR vel;                        // velocity vx, vy, vz
    s16 rotX;                           // rotation (rot.vx in DrawLeaves)
    s16 rotY;                           // rotation (rot.vy in DrawLeaves)
    s16 rotZ;                           // rotation (rot.vz in DrawLeaves)
    s16 unk1A;
    s16 drx;                            // per-frame rot.vx step
    s16 dry;                            // per-frame rot.vy step
    s16 drz;                            // per-frame rot.vz step
    s16 unk22;
} Entry;

extern Entry D_80142860_type4ELeaves[64];
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type4E_SpawnLeaf_8013DF6C(SVECTOR *pos, SVECTOR *vel, s16 limit) {
    Entry *e;
    s32 i;

    i = 0;
    e = D_80142860_type4ELeaves;

    while (i < 64) {
        if (e->active == 0) {
            e->active = 1;
            e->pos = *pos;
            e->vel = *vel;
            e->tick = 0;
            e->limit = limit;
            e->rotX = 0;
            e->rotY = 0;
            e->rotZ = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            e->drx = D_800AE9D0_rand1 >> 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            e->dry = D_800AE9D0_rand1 >> 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            e->drz = D_800AE9D0_rand1 >> 8;
            return;
        }

        i++;
        e++;
    }
}
