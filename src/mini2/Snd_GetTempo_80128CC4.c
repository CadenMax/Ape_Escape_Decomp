#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern s16 func_80132574(s16, s16, u16, s16);

s16 Snd_GetTempo_80128CC4(s16 arg0) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    return p->tempo;
}
