#include "ctx.h"
#include "sound.h"

extern s16 D_80170F1C;
extern SndCtl D_80170F00;
extern s32 D_80170EF8;

s16 Snd_GetDmaBusy_801276D8(void) {
    return D_80170F1C;
}

void func_801276E8(s32 arg0) {
    SndCtl *p = &D_80170F00;

    if (arg0 == 0) {
        p->dmaCallbackOn = 0;
    } else {
        D_80170EF8 = arg0;
        p->dmaCallbackOn = 1;
    }
}
