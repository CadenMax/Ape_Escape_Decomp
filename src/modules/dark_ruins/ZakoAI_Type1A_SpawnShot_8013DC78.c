#include "ctx.h"
#include "zakoshots.h"

extern ZakoType1AShot D_80141418_type1AShots[];
extern s32 ZakoAI_Type1A_FindFreeShot_8013DC3C(void);

void ZakoAI_Type1A_SpawnShot_8013DC78(SVECTOR *from, SVECTOR *vel, s8 owner) {
    s32 idx;
    ZakoType1AShot *shot;

    idx = ZakoAI_Type1A_FindFreeShot_8013DC3C();
    if (idx != -1) {
        shot = &D_80141418_type1AShots[idx];
        shot->x = from->vx;
        shot->y = from->vy;
        shot->z = from->vz;
        shot->vx = vel->vx;
        shot->vy = vel->vy;
        shot->vz = vel->vz;
        shot->life = 6;
        shot->owner = owner;
    }
}
