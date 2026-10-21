#include "ctx.h"
#include "sound.h"

extern SndCtl D_801806C0_sndCtl;
extern u8 D_80140192_sndMasterFadeCount;
extern void Snd_SetMasterVolume_80133BB8(u8, u8);

void Snd_StepMasterFade_80132648(void) {
    SndCtl *p;
    u16 t;
    u16 u;
    s32 q;
    s32 a;
    s32 b;
    s32 x;

    p = &D_801806C0_sndCtl;
    if (p->fadeIn != 0) {
        t = D_80140192_sndMasterFadeCount;
        if (t == p->fadeLen) {
            D_80140192_sndMasterFadeCount = 0;
            p->fadeIn = 0;
        } else {
            q = p->fadeLen;
            q = (p->fadeInVol * D_80140192_sndMasterFadeCount) / q;
            D_80140192_sndMasterFadeCount = t + 1;
            Snd_SetMasterVolume_80133BB8(q, q);
        }
    }

    if (p->fadeOut != 0) {
        u = D_80140192_sndMasterFadeCount;
        if (u == p->fadeLen) {
            D_80140192_sndMasterFadeCount = 0;
            p->fadeOut = 0;
        } else {
            x = p->fadeLen - D_80140192_sndMasterFadeCount;
            a = (p->fadeOutL * x) / p->fadeLen;
            b = (p->fadeOutR * x) / p->fadeLen;
            D_80140192_sndMasterFadeCount = u + 1;
            Snd_SetMasterVolume_80133BB8(a, b);
        }
    }
}
