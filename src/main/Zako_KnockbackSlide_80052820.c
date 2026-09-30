#include "ctx.h"
#include "zako.h"

s32 Zako_KnockbackSlide_80052820(Zako *arg0) {
    s32 rot;
    s32 newD8;
    s32 da;
    s32 negUnk60;
    s32 rotPart;

    rotPart = (s32)((u16)arg0->kbSlide << 16);
    negUnk60 = -arg0->dir.vx;
    rot = rotPart >> 19;
    arg0->velX = (s16)((negUnk60 * rot) >> 12);
    arg0->velZ = (s16)((-arg0->dir.vz * rot) >> 12);
    da = arg0->kbSlideDecel;
    newD8 = (u16)arg0->kbSlide - da;
    arg0->kbSlide = newD8;
    return (s16)newD8 < 11;
}
