#include "ctx.h"
#include "sound.h"

extern SndCtl D_80170F00_sndCtl;
extern u8 D_80135B5E_sndMasterFadeCount;

extern void Snd_SetMasterVolume_80128098(u8, u8);

void Snd_StepMasterFade_80126B28(void) {
    SndCtl *p;
    u16 cur0;
    s32 x0;
    u16 cur1;
    s32 diff;
    s32 x1;
    s32 y1;

    p = &D_80170F00_sndCtl;
    if (p->fadeIn != 0) {
        cur0 = D_80135B5E_sndMasterFadeCount;
        if (cur0 == p->fadeLen) {
            D_80135B5E_sndMasterFadeCount = 0;
            p->fadeIn = 0;
        } else {
            x0 = (p->fadeInVol * D_80135B5E_sndMasterFadeCount) / p->fadeLen;
            D_80135B5E_sndMasterFadeCount = cur0 + 1;
            Snd_SetMasterVolume_80128098(x0, x0);
        }
    }

    if (p->fadeOut != 0) {
        cur1 = D_80135B5E_sndMasterFadeCount;
        if (cur1 == p->fadeLen) {
            D_80135B5E_sndMasterFadeCount = 0;
            p->fadeOut = 0;
        } else {
            diff = p->fadeLen - D_80135B5E_sndMasterFadeCount;
            x1 = (p->fadeOutL * diff) / p->fadeLen;
            y1 = (p->fadeOutR * diff) / p->fadeLen;
            D_80135B5E_sndMasterFadeCount = cur1 + 1;
            Snd_SetMasterVolume_80128098(x1, y1);
        }
    }
}
