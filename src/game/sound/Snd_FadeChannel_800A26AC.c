#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern s16 Snd_StartFade_800A0E90(s16, s16, u16, s16);

s16 Snd_FadeChannel_800A26AC(s16 seq, u16 ch, s16 target, s16 frames) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p += seq;
    if (p->loaded != 0) {
        return Snd_StartFade_800A0E90(seq, frames, ch, target);
    }

    return -1;
}
