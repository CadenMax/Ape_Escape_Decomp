#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern SndCtl D_801806C0;
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

s16 Snd_GetTempo_801347E4(s16 arg0) {
    SndSeq *p;

    p = D_8017EBB8;
    p = &p[arg0];
    return p->tempo;
}
