#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern s32 func_80132B44(s16 arg0);
extern s16 func_80132948(s32 arg0, s16 arg1);

void func_80134D18(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p;

    p = D_8017EBB8;
    p += arg0;
    if (func_80132B44(arg0) == 0) {
        p->volScaleL = func_80132948(0x1000, arg1);
        p->volScaleR = func_80132948(0x1000, arg2);
        p->volScaleOn = 1;
    }
}
