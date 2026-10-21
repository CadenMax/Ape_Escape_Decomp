#include "ctx.h"
#include "zako.h"

extern s32 rsin(s32);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);

void ZakoAI_Type57_Sway_8013E02C(Zako *z, s16 speed, s32 amp, s32 vertical) {
    s32 prev;
    s32 delta;

    prev = (rsin(z->orbitAngle) * amp) >> 0xC;
    Zako_StepOrbitAngle_80055A08(z, speed);

    if (vertical == 0) {
        delta = ((rsin(z->orbitAngle) * amp) >> 0xC) - prev;
        z->velX = z->velX + ((z->dir.vz * delta) >> 0xC);
        z->velZ = z->velZ - ((z->dir.vx * delta) >> 0xC);
    } else {
        z->velY = (rsin(z->orbitAngle) * amp) >> 0xC;
    }
}
