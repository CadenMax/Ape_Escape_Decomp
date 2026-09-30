#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];

void Snd_SetTempo_800A30C4(s16 arg0, u16 arg1) {
    SndSeq *p;

    p = D_800F5B80_sndSeqs;
    p = &p[arg0];
    if (arg1 <= 0x3C0) {
        p->tempo = arg1;
    }
}
