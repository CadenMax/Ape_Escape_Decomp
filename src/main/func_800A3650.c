#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80[];
extern s32 func_800A1478(void);
extern s16 func_800A127C(s32, s16);

void func_800A3650(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p;

    p = D_800F5B80;
    p += arg0;
    if (func_800A1478() == 0) {
        p->volScaleL = func_800A127C(0x1000, arg1);
        p->volScaleR = func_800A127C(0x1000, arg2);
        p->volScaleOn = 1;
    }
}
