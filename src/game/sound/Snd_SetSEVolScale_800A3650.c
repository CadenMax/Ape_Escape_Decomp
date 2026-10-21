#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern s32 Snd_WaitTickIdle_800A1478(void);
extern s16 Snd_ClampVolume_800A127C(s32, s16);

void Snd_SetSEVolScale_800A3650(s16 seq, s16 volL, s16 volR) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p += seq;

    if (Snd_WaitTickIdle_800A1478() == 0) {
        p->volScaleL = Snd_ClampVolume_800A127C(0x1000, volL);
        p->volScaleR = Snd_ClampVolume_800A127C(0x1000, volR);
        p->volScaleOn = 1;
    }
}
