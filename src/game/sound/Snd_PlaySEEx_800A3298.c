#include "ctx.h"
#include "sound.h"

extern SndCtl D_800F7680_sndCtl;

extern s32 Snd_WaitTickIdle_800A1478(void);
extern s16 Snd_ClampVolume_800A127C(s32, s16);
extern s32 Snd_StartSE_8009EA20(s32 arg0, s32 arg1, s32 arg2);

s16 Snd_PlaySEEx_800A3298(u8 bank, u8 prog, u8 key, s16 volL, s16 volR, s16 pitch) {
    SndCtl *ctrl;
    u8 bankId;

    ctrl = &D_800F7680_sndCtl;
    bankId = bank;

    if (Snd_WaitTickIdle_800A1478() != 0) {
        return -1;
    }

    if (bank & 0x80) {
        bankId = bank & 0x7F;
        ctrl->seReverb = 1;
    }

    ctrl->seVolL = Snd_ClampVolume_800A127C(0x1000, volL);
    ctrl->seVolR = Snd_ClampVolume_800A127C(0x1000, volR);
    ctrl->sePitch = pitch;
    ctrl->sePending = 1;
    return Snd_StartSE_8009EA20(bankId, prog, key);
}
