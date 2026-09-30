#include "ctx.h"
#include "sound.h"

extern SndCtl D_80170F00_sndCtl;

extern s32 Snd_WaitTickIdle_80127024(void);
extern s16 Snd_ClampVolume_80126E28(s32, s16);
extern s32 Snd_StartSE_801245F4(s32, s32, s32);

s16 Snd_PlaySEEx_80128E5C(u8 arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5) {
    SndCtl *p = &D_80170F00_sndCtl;
    u8 id = arg0;

    if (Snd_WaitTickIdle_80127024() != 0) {
        return -1;
    }
    if (arg0 & 0x80) {
        id = arg0 & 0x7F;
        p->seReverb = 1;
    }
    p->seVolL = Snd_ClampVolume_80126E28(0x1000, arg3);
    p->seVolR = Snd_ClampVolume_80126E28(0x1000, arg4);
    p->sePitch = arg5;
    p->sePending = 1;
    return Snd_StartSE_801245F4(id, arg1, arg2);
}
