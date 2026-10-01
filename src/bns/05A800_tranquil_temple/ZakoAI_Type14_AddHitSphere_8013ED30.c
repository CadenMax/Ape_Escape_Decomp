#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

void ZakoAI_Type14_AddHitSphere_8013ED30(Zako *z, s16 px, s16 py, s16 pz) {
    SVECTOR pos;

    pos.vx = px;
    pos.vy = py;
    pos.vz = pz;
    Effect_SpawnSmoke_8006D5A8(&pos);
    Zako_AddHitSphereNear_80058240(z, (s16)(z->radius + 0x32), pos.vx, pos.vy, (s32)pos.vz, (s32)z->attack, (s32)z->collFlags);
}
