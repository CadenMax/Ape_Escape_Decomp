#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnPuff_8006D5A8(s16 *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

// also spawns a puff (Effect_SpawnPuff) at the point on every call
void ZakoAI_Type14_AddBodyHitSphere_8013EBBC(Zako *self, s16 x, s16 y, s16 z) {
    s16 pos[3];

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    Effect_SpawnPuff_8006D5A8(pos);
    Zako_AddHitSphereNear_80058240(self, (s16)(self->radius + 0x32), pos[0], pos[1], (s32)pos[2], (s32)self->attack, (s32)self->collFlags);
}
