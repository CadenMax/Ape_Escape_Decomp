#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 rsin(s32);
extern int abs(int);

void ZakoAI_Type3E_SetVelY_8013D85C(Zako *z, s32 vel, s32 maxVel) {
    Zako_StepOrbitAngle_80055A08(z, 0x3C);

    if (maxVel < abs(vel)) {
        vel = (vel > 0) ? maxVel : -maxVel;
    }

    z->velY = (s16) (vel + ((rsin(z->orbitAngle) * 0x1E) >> 0xC));
}
