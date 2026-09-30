#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);

void Zako_OrbitHome_80055E8C(Zako *z, s16 speed) {
    s16 x;
    s16 zPos;

    x = z->homeX + ((func_8002FC40(z->orbitAngle) * z->areaRadius) >> 12);
    zPos = z->homeZ + ((func_8002FB70(z->orbitAngle) * z->areaRadius) >> 12);
    Zako_StepOrbitAngle_80055A08(z, z->orbitStep);
    Zako_WalkToXZ_80055AC0(z, x, zPos, speed);
}
