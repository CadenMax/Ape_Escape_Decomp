#include "ctx.h"
#include "sound.h"

extern s16 D_800F769C;
extern SndCtl D_800F7680;
extern s32 D_800B4EAC;

s16 Snd_GetDmaBusy_800A1B04(void) {
    return D_800F769C;
}

void func_800A1B14(s32 arg0) {
    SndCtl *p = &D_800F7680;

    if (arg0 == 0) {
        p->dmaCallbackOn = 0;
    } else {
        D_800B4EAC = arg0;
        p->dmaCallbackOn = 1;
    }
}
