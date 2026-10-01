#include "ctx.h"
#include "sound.h"

extern s16 D_800F769C_sndDmaBusy;
extern SndCtl D_800F7680_sndCtl;
extern s32 D_800B4EAC_sndDmaCallback;

s16 Snd_GetDmaBusy_800A1B04(void) {
    return D_800F769C_sndDmaBusy;
}

void func_800A1B14(s32 callback) {
    SndCtl *p = &D_800F7680_sndCtl;

    if (callback == 0) {
        p->dmaCallbackOn = 0;
    } else {
        D_800B4EAC_sndDmaCallback = callback;
        p->dmaCallbackOn = 1;
    }
}
