#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80[];

s16 Snd_GetTempo_800A3100(s16 arg0) {
    SndSeq *p;

    p = D_800F5B80;
    p = &p[arg0];
    return p->tempo;
}
