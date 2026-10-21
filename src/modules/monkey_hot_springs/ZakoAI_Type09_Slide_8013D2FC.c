#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void ZakoAI_Type09_GroundStepAhead_8013D230(Zako *);

// declared void, but GroundStepAhead's v0 passes through and SpinSlide tests it
void ZakoAI_Type09_Slide_8013D2FC(Zako *z, s16 ramp, s32 reverse) {
    Zako_StepSpeedRamp_80056DE4(z, 0, 0, ramp);
    z->velX = (s16) ((rcos(z->orbitAngle) * ((s32) ((u16)z->unkA8 << 0x10) >> 0x13)) >> 0xC);
    z->velZ = (s16) ((rsin(z->orbitAngle) * ((s32) ((u16)z->unkA8 << 0x10) >> 0x13)) >> 0xC);

    if (reverse != 0) {
        z->velX = z->velX * -1;
        z->velZ = z->velZ * -1;
    }

    ZakoAI_Type09_GroundStepAhead_8013D230(z);
}
