#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern s32 Snd_WaitTickIdle_800A1478(void);
extern s16 Snd_ClampVolume_800A127C(s32, s16);

void Snd_SetSEVolScale_800A3650(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p += arg0;
    if (Snd_WaitTickIdle_800A1478() == 0) {
        p->volScaleL = Snd_ClampVolume_800A127C(0x1000, arg1);
        p->volScaleR = Snd_ClampVolume_800A127C(0x1000, arg2);
        p->volScaleOn = 1;
    }
}
