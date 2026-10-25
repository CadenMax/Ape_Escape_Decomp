#include "ctx.h"
#include "zako.h"

extern s32 rcos(s16);
extern s32 rsin(s16);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);
extern s32 Zako_WalkToXZ_80055AC0(Zako *z, s32 targetX, s32 targetZ, s32 step);

void Zako_OrbitHome_80055E8C(Zako *z, s16 speed) {
    s16 x;
    s16 zPos;

    x = z->homeX + ((rcos(z->orbitAngle) * z->areaRadius) >> 12);
    zPos = z->homeZ + ((rsin(z->orbitAngle) * z->areaRadius) >> 12);
    Zako_StepOrbitAngle_80055A08(z, z->orbitStep);
    Zako_WalkToXZ_80055AC0(z, x, zPos, speed);
}
