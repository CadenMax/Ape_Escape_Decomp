#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern s16 Snd_StartFade_800A0E90(s16, s16, u16, s16);

s16 Snd_FadeChannel_800A26AC(s16 arg0, u16 arg1, s16 arg2, s16 arg3) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p += arg0;
    if (p->loaded != 0) {
        return Snd_StartFade_800A0E90(arg0, arg3, arg1, arg2);
    }
    return -1;
}
