#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void ZakoAI_Type09_AtLedge_8013D230(Zako *);

void ZakoAI_Type09_Slide_8013D2FC(Zako *arg0, s16 arg1, s32 arg2) {
    Zako_StepSpeedRamp_80056DE4(arg0, 0, 0, arg1);
    arg0->velX = (s16) ((func_8002FC40(arg0->orbitAngle) * ((s32) ((u16)arg0->unkA8 << 0x10) >> 0x13)) >> 0xC);
    arg0->velZ = (s16) ((func_8002FB70(arg0->orbitAngle) * ((s32) ((u16)arg0->unkA8 << 0x10) >> 0x13)) >> 0xC);
    if (arg2 != 0) {
        arg0->velX = arg0->velX * -1;
        arg0->velZ = arg0->velZ * -1;
    }
    ZakoAI_Type09_AtLedge_8013D230(arg0);
}
