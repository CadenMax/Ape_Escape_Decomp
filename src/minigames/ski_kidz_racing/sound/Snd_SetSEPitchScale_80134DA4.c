#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern s32 Snd_WaitTickIdle_80132B44(s16 arg0);

void Snd_SetSEPitchScale_80134DA4(s16 seq, s32 scale) {
    SndSeq *p;

    p = D_8017EBB8_sndSeqs;
    p += seq;

    if (Snd_WaitTickIdle_80132B44(seq) == 0) {
        p->pitchScale = scale & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
