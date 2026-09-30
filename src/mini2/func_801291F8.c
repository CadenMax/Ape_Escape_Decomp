#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8[];
extern s32 func_80127024(s16 arg0);
extern s16 func_80126E28(s32 arg0, s16 arg1);

void func_801291F8(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p;

    p = D_8016F3F8;
    p += arg0;
    if (func_80127024(arg0) == 0) {
        p->volScaleL = func_80126E28(0x1000, arg1);
        p->volScaleR = func_80126E28(0x1000, arg2);
        p->volScaleOn = 1;
    }
}

void func_80129284(s16 arg0, s32 arg1) {
    SndSeq *p;

    p = D_8016F3F8;
    p += arg0;
    if (func_80127024(arg0) == 0) {
        p->pitchScale = arg1 & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
