#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s;

extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s16, s16, s16);

void ZakoAI_Type0A_HitSphereAhead_8013DE0C(Zako *z, s32 dist, s32 radius) {
    Vec3s pos;

    pos.vx = z->posX + ((z->dir.vx * dist) >> 12);
    pos.vy = z->posY;
    pos.vz = z->posZ + ((z->dir.vz * dist) >> 12);
    Zako_AddHitSphereNear_80058240(z, radius, pos.vx, pos.vy, pos.vz, z->attack, z->collFlags);
}
