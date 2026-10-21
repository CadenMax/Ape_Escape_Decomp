#include "ctx.h"
#include "sound.h"

extern SndCtl D_800F7680_sndCtl;
extern u8 D_800B44E2_sndMasterFadeCount;

extern void Snd_SetMasterVolume_800A24C0(s32, s32);

void Snd_StepMasterFade_800A0F64(void) {
    SndCtl *p = &D_800F7680_sndCtl;
    u16 count;
    u16 count2;
    s16 dx;
    s16 dy;
    s32 diff;

    if (p->fadeIn != 0) {
        count = D_800B44E2_sndMasterFadeCount;
        if (count == p->fadeLen) {
            D_800B44E2_sndMasterFadeCount = 0;
            p->fadeIn = 0;
        } else {
            dx = p->fadeInVol * D_800B44E2_sndMasterFadeCount / p->fadeLen;
            D_800B44E2_sndMasterFadeCount = count + 1;
            Snd_SetMasterVolume_800A24C0(dx, dx);
        }
    }

    if (p->fadeOut != 0) {
        count2 = D_800B44E2_sndMasterFadeCount;
        if (count2 == p->fadeLen) {
            D_800B44E2_sndMasterFadeCount = 0;
            p->fadeOut = 0;
        } else {
            diff = p->fadeLen - D_800B44E2_sndMasterFadeCount;
            dx = p->fadeOutL * diff / p->fadeLen;
            dy = p->fadeOutR * diff / p->fadeLen;
            D_800B44E2_sndMasterFadeCount = count2 + 1;
            Snd_SetMasterVolume_800A24C0(dx, dy);
        }
    }
}
