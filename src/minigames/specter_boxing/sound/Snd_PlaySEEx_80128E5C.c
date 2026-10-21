#include "ctx.h"
#include "sound.h"

extern SndCtl D_80170F00_sndCtl;

extern s32 Snd_WaitTickIdle_80127024(void);
extern s16 Snd_ClampVolume_80126E28(s32, s16);
extern s32 Snd_StartSE_801245F4(s32, s32, s32);

s16 Snd_PlaySEEx_80128E5C(u8 rawId, u8 prog, u8 key, s16 volL, s16 volR, s16 pitch) {
    SndCtl *p = &D_80170F00_sndCtl;
    u8 id = rawId;

    if (Snd_WaitTickIdle_80127024() != 0) {
        return -1;
    }

    if (rawId & 0x80) {
        id = rawId & 0x7F;
        p->seReverb = 1;
    }

    p->seVolL = Snd_ClampVolume_80126E28(0x1000, volL);
    p->seVolR = Snd_ClampVolume_80126E28(0x1000, volR);
    p->sePitch = pitch;
    p->sePending = 1;
    return Snd_StartSE_801245F4(id, prog, key);
}
