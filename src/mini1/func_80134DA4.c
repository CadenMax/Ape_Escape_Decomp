#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern s32 func_80132B44(s16 arg0);

void func_80134DA4(s16 arg0, s32 arg1) {
    SndSeq *p;

    p = D_8017EBB8;
    p += arg0;
    if (func_80132B44(arg0) == 0) {
        p->pitchScale = arg1 & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
