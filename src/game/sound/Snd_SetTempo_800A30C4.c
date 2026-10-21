#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];

void Snd_SetTempo_800A30C4(s16 seq, u16 tempo) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];

    if (tempo <= 0x3C0) {
        p->tempo = tempo;
    }
}
