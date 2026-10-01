#include "ctx.h"
#include "zakoshots.h"

extern ZakoType6BPuff D_80144A28_type6BPuffs[];

extern void Effect_SpawnSmokeStill_8006D5C8(ZakoType6BPuff *);
extern void ZakoAI_Type6B_PuffHitTest_8013F018(ZakoType6BPuff *);

void ZakoAI_Type6B_UpdatePuffs_8013F0CC(void) {
    s32 i;
    ZakoType6BPuff *p;

    for (i = 7; i >= 0; i--) {
        p = &D_80144A28_type6BPuffs[i];
        if (p->life != 0) {
            p->life = p->life - 1;
            p->x = p->x + p->vx;
            p->y = p->y + p->vy;
            p->z = p->z + p->vz;
            Effect_SpawnSmokeStill_8006D5C8(p);
            if (p->hurts != 0) {
                ZakoAI_Type6B_PuffHitTest_8013F018(p);
            }
        }
    }
}
