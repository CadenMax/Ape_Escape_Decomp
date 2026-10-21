#include "ctx.h"
#include "zako.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s32, s32, s32, s32, s32);

s32 ZakoAI_Type14_ExplosionStep_8013F4F0(Zako *self, s32 steps, s32 step) {
    Vec3u pos;

    if (step == 2) {
        Obj_PlaySE_80055424(self, 0x79);
    }

    pos.x = self->rootTrans[0];
    pos.y = self->rootTrans[1];
    pos.z = self->rootTrans[2];
    Zako_AddHitSphereNear_80058240(self, (s16) ((step * 0x118) / steps), (s16) pos.x, (s16) pos.y, (s16) pos.z, self->attack, self->collFlags);
    return step == steps;
}
