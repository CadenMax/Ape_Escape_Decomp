#include "ctx.h"
#include "zako.h"

extern s32 func_8002FB70(s32);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);

void ZakoAI_Type57_Sway_8013E02C(Zako *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 temp_s4;
    s32 temp_v0;

    temp_s4 = (func_8002FB70(arg0->orbitAngle) * arg2) >> 0xC;
    Zako_StepOrbitAngle_80055A08(arg0, arg1);
    if (arg3 == 0) {
        temp_v0 = ((func_8002FB70(arg0->orbitAngle) * arg2) >> 0xC) - temp_s4;
        arg0->velX = arg0->velX + ((arg0->dir.vz * temp_v0) >> 0xC);
        arg0->velZ = arg0->velZ - ((arg0->dir.vx * temp_v0) >> 0xC);
    } else {
        arg0->velY = (func_8002FB70(arg0->orbitAngle) * arg2) >> 0xC;
    }
}
