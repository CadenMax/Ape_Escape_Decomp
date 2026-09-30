#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s;

extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s16, s16, s16);

void ZakoAI_Type0A_HitSphereAhead_8013DE0C(Zako *e, s32 arg1, s32 arg2) {
    Vec3s sv;

    sv.vx = e->posX + ((e->dir.vx * arg1) >> 12);
    sv.vy = e->posY;
    sv.vz = e->posZ + ((e->dir.vz * arg1) >> 12);
    Zako_AddHitSphereNear_80058240(e, arg2, sv.vx, sv.vy, sv.vz, e->attack, e->collFlags);
}
