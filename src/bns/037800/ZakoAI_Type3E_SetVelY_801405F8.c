#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 func_8002FB70(s16);
extern int abs(int);

void ZakoAI_Type3E_SetVelY_801405F8(Zako *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    Zako_StepOrbitAngle_80055A08(arg0, 0x3C);
    if (arg2 < abs(arg1)) {
        temp = arg2;
        if (arg1 <= 0) {
            temp = -temp;
        }
        arg1 = temp;
    }
    arg0->velY = (s16)(arg1 + ((func_8002FB70(arg0->orbitAngle) * 0x1E) >> 0xC));
}
