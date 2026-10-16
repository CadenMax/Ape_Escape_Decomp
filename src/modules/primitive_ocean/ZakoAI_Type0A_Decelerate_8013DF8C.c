#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);

void ZakoAI_Type0A_Decelerate_8013DF8C(Zako *z) {
    s32 speed;

    Zako_StepSpeedRamp_80056DE4(z, 0, 0, -4);
    speed = (s32) ((s32) ((u16)z->unkA8 << 0x10) >> 0x13);
    z->posX += (z->dir.vx * speed) >> 0xC;
    z->posZ += (z->dir.vz * speed) >> 0xC;
}
