#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern s16 func_80132574(s16, s16, u16, s16);

void Snd_SetTempo_80128C88(s16 arg0, u16 arg1) {
    SndSeq *p;

    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    if (arg1 <= 0x3C0) {
        p->tempo = arg1;
    }
}
