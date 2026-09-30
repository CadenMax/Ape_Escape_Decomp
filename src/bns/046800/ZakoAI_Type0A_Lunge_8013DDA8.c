#include "ctx.h"
#include "zako.h"

extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void ZakoAI_Type0A_CheckArrived_8013DCF8(Zako *, s32, s32, s32);

void ZakoAI_Type0A_Lunge_8013DDA8(Zako *arg0, s16 arg1) {
    s32 temp_a2;
    s32 temp_a3;
    s32 x;
    s32 y;

    Zako_SetForwardVel_80056220(arg0, arg1);
    temp_a2 = arg0->velX;
    x = arg0->posX + temp_a2;
    temp_a3 = arg0->velZ;
    y = arg0->posZ + temp_a3;
    arg0->posX = x;
    arg0->posZ = y;
    ZakoAI_Type0A_CheckArrived_8013DCF8(arg0, arg1, temp_a2, temp_a3);
}
