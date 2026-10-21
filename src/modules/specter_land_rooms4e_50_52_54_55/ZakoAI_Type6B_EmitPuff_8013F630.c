#include "ctx.h"
#include "zako.h"

extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void ZakoAI_Type6B_SpawnPuff_8013EF5C(SVECTOR *, SVECTOR *, s32, s32);

void ZakoAI_Type6B_EmitPuff_8013F630(Zako *z) {
    SVECTOR dir;
    SVECTOR *a = (SVECTOR *)z->attach0;
    SVECTOR *b = (SVECTOR *)z->attach1;

    dir.vx = a->vx - b->vx;
    dir.vy = a->vy - b->vy;
    dir.vz = a->vz - b->vz;
    VectorNormalSS(&dir, &dir);
    dir.vx = dir.vx / 64;
    dir.vy = dir.vy / 64;
    dir.vz = dir.vz / 64;

    if (z->anim == 5) {
        ZakoAI_Type6B_SpawnPuff_8013EF5C(a, &dir, z->slot, 0);
    } else {
        ZakoAI_Type6B_SpawnPuff_8013EF5C(a, &dir, z->slot, 1);
    }
}
