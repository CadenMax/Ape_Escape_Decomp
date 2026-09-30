#include "ctx.h"
#include "sound.h"

extern s16 D_80170F1C_sndDmaBusy;
extern SndCtl D_80170F00_sndCtl;
extern s32 D_80170EF8_sndDmaCallback;

s16 Snd_GetDmaBusy_801276D8(void) {
    return D_80170F1C_sndDmaBusy;
}

void func_801276E8(s32 callback) {
    SndCtl *p = &D_80170F00_sndCtl;

    if (callback == 0) {
        p->dmaCallbackOn = 0;
    } else {
        D_80170EF8_sndDmaCallback = callback;
        p->dmaCallbackOn = 1;
    }
}
