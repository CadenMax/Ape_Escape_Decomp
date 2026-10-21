#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern s32 Snd_WaitTickIdle_800A1478(s16 arg0);

void Snd_SetSEPitchScale_800A36DC(s16 seq, s32 scale) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p += seq;

    if (Snd_WaitTickIdle_800A1478(seq) == 0) {
        p->pitchScale = scale & 0x3FFF;
        p->pitchScaleOn = 1;
    }
}
