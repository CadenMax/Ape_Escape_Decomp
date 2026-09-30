#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

void Snd_SetTempo_801347A8(s16 arg0, u16 arg1) {
    SndSeq *p;

    p = D_8017EBB8_sndSeqs;
    p = &p[arg0];
    if (arg1 <= 0x3C0) {
        p->tempo = arg1;
    }
}
