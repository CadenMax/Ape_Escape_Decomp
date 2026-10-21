#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern s32 Snd_WaitTickIdle_80132B44(s16 arg0);
extern s16 Snd_ClampVolume_80132948(s32 arg0, s16 arg1);

void Snd_SetSEVolScale_80134D18(s16 seq, s16 volL, s16 volR) {
    SndSeq *p;

    p = D_8017EBB8_sndSeqs;
    p += seq;

    if (Snd_WaitTickIdle_80132B44(seq) == 0) {
        p->volScaleL = Snd_ClampVolume_80132948(0x1000, volL);
        p->volScaleR = Snd_ClampVolume_80132948(0x1000, volR);
        p->volScaleOn = 1;
    }
}
