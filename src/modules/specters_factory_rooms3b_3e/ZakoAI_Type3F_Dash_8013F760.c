#include "ctx.h"
#include "zako.h"

extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s16);
extern void ZakoAI_Type3F_EffectPair_8013EC78(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type3F_Dash_8013F760(Zako *z, s16 decel) {
    s32 speed;

    if (Zako_StepSpeedRamp_80056DE4(z, 0, 0, decel) != 0) {
        return 1;
    }

    speed = (s32) ((u16)z->unkA8 << 0x10) >> 0x13;
    z->posX = z->posX + ((z->dir.vx * speed) >> 0xC);
    z->posZ = z->posZ + ((z->dir.vz * speed) >> 0xC);

    if (speed >= 0xB) {
        ZakoAI_Type3F_EffectPair_8013EC78(z, 0xB4, 0x32, 0, 5);
    }

    return 0;
}
