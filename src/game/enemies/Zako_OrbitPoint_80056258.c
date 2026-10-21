#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);
extern s32 rcos(s32);
extern s32 rsin(s32);

void Zako_OrbitPoint_80056258(Zako *z, s16 cx, s16 cz, s16 radius, s16 step) {
    Zako_StepOrbitAngle_80055A08(z, step);
    z->posX = cx + ((rcos(z->orbitAngle) * radius) >> 12);
    z->posZ = cz + ((rsin(z->orbitAngle) * radius) >> 12);

    if ((z->flags.w >> 19) & 1) {
        z->heading = (z->orbitAngle + 0xC00) % 0x1000;
    } else {
        z->heading = (z->orbitAngle + 0x400) % 0x1000;
    }

    z->dir.vx = rcos(z->heading);
    z->dir.vz = rsin(z->heading);
}
