#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern s16 func_80132574(s16, s16, u16, s16);

void Snd_SetTempo_80128C88(s16 seq, u16 tempo) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];

    if (tempo <= 0x3C0) {
        p->tempo = tempo;
    }
}
