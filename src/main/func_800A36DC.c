#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80[];
extern s32 func_800A1478(s16 arg0);

void func_800A36DC(s16 arg0, s32 arg1) {
    SndSeq *p;

    p = D_800F5B80;
    p += arg0;
    if (func_800A1478(arg0) == 0) {
        p->pitchScale = arg1 & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
