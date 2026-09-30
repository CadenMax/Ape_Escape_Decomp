#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type02_PlaySENear_801413AC(Zako *, s32);

void ZakoAI_Type02_StepDust_801413F8(Zako *arg0) {
    s16 temp_a0;
    s16 temp_v1;
    s32 temp_s4;
    s32 temp_s3;
    s32 temp_s2;
    s32 temp_s1;
    u16 base;
    u16 state;

    temp_a0 = arg0->dir.vx;
    temp_v1 = arg0->dir.vz;
    temp_s4 = (temp_a0 * 0x7D) >> 0xC;
    temp_s3 = (temp_v1 * 0x7D) >> 0xC;
    temp_s2 = ((-temp_v1) * 0x19) >> 0xC;
    temp_s1 = (temp_a0 * 0x19) >> 0xC;
    base = arg0->animTable[arg0->anim * 2];
    state = arg0->animFrame;
    if ((state != base + 0xA) && (state != base + 0x11)) {
        return;
    }
    Zako_SpawnEffect_80057524(arg0, 4, temp_s4 + temp_s2, 0x64, temp_s3 + temp_s1);
    Zako_SpawnEffect_80057524(arg0, 4, temp_s4 - temp_s2, 0x64, temp_s3 - temp_s1);
    ZakoAI_Type02_PlaySENear_801413AC(arg0, 0xBA);
}
