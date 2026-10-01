#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void Zako_OrbitPoint_80056258(Zako *z, s16 cx, s16 cz, s16 radius, s16 step) {
    Zako_StepOrbitAngle_80055A08(z, step);
    z->posX = cx + ((func_8002FC40(z->orbitAngle) * radius) >> 12);
    z->posZ = cz + ((func_8002FB70(z->orbitAngle) * radius) >> 12);
    if ((z->flags.w >> 19) & 1) {
        z->heading = (z->orbitAngle + 0xC00) % 0x1000;
    } else {
        z->heading = (z->orbitAngle + 0x400) % 0x1000;
    }
    z->dir.vx = func_8002FC40(z->heading);
    z->dir.vz = func_8002FB70(z->heading);
}
