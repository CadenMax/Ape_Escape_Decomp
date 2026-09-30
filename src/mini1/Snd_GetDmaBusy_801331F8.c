#include "ctx.h"
#include "sound.h"

extern s16 D_801806DC_sndDmaBusy;
extern SndCtl D_801806C0_sndCtl;
extern s32 D_801806B8_sndDmaCallback;

s16 Snd_GetDmaBusy_801331F8(void) {
    return D_801806DC_sndDmaBusy;
}

void func_80133208(s32 arg0) {
    SndCtl *p = &D_801806C0_sndCtl;

    if (arg0 == 0) {
        p->dmaCallbackOn = 0;
    } else {
        D_801806B8_sndDmaCallback = arg0;
        p->dmaCallbackOn = 1;
    }
}
