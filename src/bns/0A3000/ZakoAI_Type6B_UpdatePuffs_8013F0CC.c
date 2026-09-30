#include "ctx.h"

typedef struct Particle {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 unkE;
    s8  life;
    s8  unk11;
    s8  unk12;
    s8  unk13;
} Particle;

extern Particle D_80144A28_type6BPuffs[];

extern void Effect_SpawnSmokeStill_8006D5C8(Particle *);
extern void ZakoAI_Type6B_PuffHitTest_8013F018(Particle *);

void ZakoAI_Type6B_UpdatePuffs_8013F0CC(void) {
    s32 i;
    Particle *p;

    for (i = 7; i >= 0; i--) {
        p = &D_80144A28_type6BPuffs[i];
        if (p->life != 0) {
            p->life = p->life - 1;
            p->x = p->x + p->vx;
            p->y = p->y + p->vy;
            p->z = p->z + p->vz;
            Effect_SpawnSmokeStill_8006D5C8(p);
            if (p->unk13 != 0) {
                ZakoAI_Type6B_PuffHitTest_8013F018(p);
            }
        }
    }
}
