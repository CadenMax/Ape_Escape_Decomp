#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);

void Zako_OrbitHome_80055E8C(Zako *arg0, s16 arg1) {
    s16 x;
    s16 y;

    x = arg0->homeX + ((func_8002FC40(arg0->orbitAngle) * arg0->areaRadius) >> 12);
    y = arg0->homeZ + ((func_8002FB70(arg0->orbitAngle) * arg0->areaRadius) >> 12);
    Zako_StepOrbitAngle_80055A08(arg0, arg0->orbitStep);
    Zako_WalkToXZ_80055AC0(arg0, x, y, arg1);
}
