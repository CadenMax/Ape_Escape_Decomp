#include "ctx.h"
#include "zako.h"

extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type6C_Hover_8013E948(Zako *z) {
    s32 bob;
    Zako_StepOrbitAngle_80055A08(z, 0x10);
    bob = ((func_8002FB70(z->orbitAngle) << 7) >> 12) + 0xC8;
    z->posY = z->homeY - bob;
}
