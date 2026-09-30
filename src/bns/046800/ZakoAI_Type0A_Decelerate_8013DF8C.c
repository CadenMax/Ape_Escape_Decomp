#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);

void ZakoAI_Type0A_Decelerate_8013DF8C(Zako *arg0) {
    s32 temp;

    Zako_StepSpeedRamp_80056DE4(arg0, 0, 0, -4);
    temp = (s32) ((s32) ((u16)arg0->unkA8 << 0x10) >> 0x13);
    arg0->posX += (arg0->dir.vx * temp) >> 0xC;
    arg0->posZ += (arg0->dir.vz * temp) >> 0xC;
}
