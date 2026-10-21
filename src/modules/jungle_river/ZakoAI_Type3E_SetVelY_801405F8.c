#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 rsin(s16);
extern int abs(int);

void ZakoAI_Type3E_SetVelY_801405F8(Zako *z, s32 vy, s32 maxSpeed) {
    s32 clamped;

    Zako_StepOrbitAngle_80055A08(z, 0x3C);

    if (maxSpeed < abs(vy)) {
        clamped = maxSpeed;

        if (vy <= 0) {
            clamped = -clamped;
        }

        vy = clamped;
    }

    z->velY = (s16)(vy + ((rsin(z->orbitAngle) * 0x1E) >> 0xC));
}
