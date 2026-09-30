#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type6C_Hover_8013E948(Zako *arg0) {
    s32 temp;
    Zako_StepOrbitAngle_80055A08(arg0, 0x10);
    temp = ((func_8002FB70(arg0->orbitAngle) << 7) >> 12) + 0xC8;
    arg0->posY = arg0->homeY - temp;
}
