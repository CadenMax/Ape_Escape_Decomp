#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 func_8002FB70(s32);
extern int abs(int);

void ZakoAI_Type3E_SetVelY_8013D85C(Zako *arg0, s32 arg1, s32 arg2) {
    Zako_StepOrbitAngle_80055A08(arg0, 0x3C);
    if (arg2 < abs(arg1)) {
        arg1 = (arg1 > 0) ? arg2 : -arg2;
    }
    arg0->velY = (s16) (arg1 + ((func_8002FB70(arg0->orbitAngle) * 0x1E) >> 0xC));
}
