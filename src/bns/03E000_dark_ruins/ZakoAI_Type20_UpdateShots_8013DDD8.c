#include "ctx.h"
#include "zakoshots.h"

extern ZakoType1AShot D_80141418_type1AShots[];

extern void Effect_SpawnSmoke_8006D5A8(ZakoType1AShot *);
extern void ZakoAI_Type20_ShotHitTest_8013DD24(ZakoType1AShot *);

void ZakoAI_Type20_UpdateShots_8013DDD8(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        ZakoType1AShot *p = &D_80141418_type1AShots[i];
        if (p->life != 0) {
            p->life = p->life - 1;
            p->x = p->x + p->vx;
            p->y = p->y + p->vy;
            p->z = p->z + p->vz;
            Effect_SpawnSmoke_8006D5A8(p);
            ZakoAI_Type20_ShotHitTest_8013DD24(p);
        }
    }
}
