#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s16);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void Zako_OrbitPoint_80056258(Zako *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    Zako_StepOrbitAngle_80055A08(arg0, arg4);
    arg0->posX = arg1 + ((func_8002FC40(arg0->orbitAngle) * arg3) >> 12);
    arg0->posZ = arg2 + ((func_8002FB70(arg0->orbitAngle) * arg3) >> 12);
    if ((arg0->flags.w >> 19) & 1) {
        arg0->heading = (arg0->orbitAngle + 0xC00) % 0x1000;
    } else {
        arg0->heading = (arg0->orbitAngle + 0x400) % 0x1000;
    }
    arg0->dir.vx = func_8002FC40(arg0->heading);
    arg0->dir.vz = func_8002FB70(arg0->heading);
}
