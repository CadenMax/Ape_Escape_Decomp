#include "ctx.h"
#include "zako.h"

extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s16);
extern void ZakoAI_Type3F_EffectPair_8013EC78(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type3F_Dash_8013F760(Zako *arg0, s16 arg1) {
    s32 temp_a0;

    if (Zako_StepSpeedRamp_80056DE4(arg0, 0, 0, arg1) != 0) {
        return 1;
    }
    temp_a0 = (s32) ((u16)arg0->unkA8 << 0x10) >> 0x13;
    arg0->posX = arg0->posX + ((arg0->dir.vx * temp_a0) >> 0xC);
    arg0->posZ = arg0->posZ + ((arg0->dir.vz * temp_a0) >> 0xC);
    if (temp_a0 >= 0xB) {
        ZakoAI_Type3F_EffectPair_8013EC78(arg0, 0xB4, 0x32, 0, 5);
    }
    return 0;
}
