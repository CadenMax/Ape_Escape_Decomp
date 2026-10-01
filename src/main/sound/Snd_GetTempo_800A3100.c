#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];

s16 Snd_GetTempo_800A3100(s16 seq) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    return p->tempo;
}
