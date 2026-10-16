#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnPuff_8006D5A8(SVECTOR *v);
extern void Zako_AddHitSphereNear_80058240(Zako *o, s16 a, s16 b, s16 c, s32 d, s32 e, s32 f);

void ZakoAI_Type14_AddBodyHitSphere_8013F484(Zako *self, s16 x, s16 y, s16 z) {
    SVECTOR pos;

    pos.vx = x;
    pos.vy = y;
    pos.vz = z;
    Effect_SpawnPuff_8006D5A8(&pos); // a puff on every call, not only the sphere
    Zako_AddHitSphereNear_80058240(self, (s16)(self->radius + 0x32), pos.vx, pos.vy, (s32)pos.vz, (s32)self->attack, (s32)self->collFlags);
}
