#include "ctx.h"
#include "zako.h"

s32 Zako_KnockbackSlide_80052820(Zako *z) {
    s32 speed;
    s32 slide;
    s32 decel;
    s32 negDirX;
    s32 rotPart;

    rotPart = (s32)((u16)z->kbSlide << 16);
    negDirX = -z->dir.vx;
    speed = rotPart >> 19;
    z->velX = (s16)((negDirX * speed) >> 12);
    z->velZ = (s16)((-z->dir.vz * speed) >> 12);
    decel = z->kbSlideDecel;
    slide = (u16)z->kbSlide - decel;
    z->kbSlide = slide;
    return (s16)slide < 11;
}
