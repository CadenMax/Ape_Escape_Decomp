#include "ctx.h"
#include "sound.h"

extern SndCtl D_801806C0_sndCtl;

extern s32 Snd_WaitTickIdle_80132B44(void);
extern s16 Snd_ClampVolume_80132948(s32, s16);
extern s32 Snd_StartSE_80130114(s32, s32, s32);

s16 Snd_PlaySEEx_8013497C(u8 bank, u8 prog, u8 key, s16 volL, s16 volR, s16 pitch) {
    SndCtl *p = &D_801806C0_sndCtl;
    u8 id = bank;

    if (Snd_WaitTickIdle_80132B44() != 0) {
        return -1;
    }

    if (bank & 0x80) {
        id = bank & 0x7F;
        p->seReverb = 1;
    }

    p->seVolL = Snd_ClampVolume_80132948(0x1000, volL);
    p->seVolR = Snd_ClampVolume_80132948(0x1000, volR);
    p->sePitch = pitch;
    p->sePending = 1;
    return Snd_StartSE_80130114(id, prog, key);
}
