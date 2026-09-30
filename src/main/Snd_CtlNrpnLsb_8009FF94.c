#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];

void Snd_CtlNrpnLsb_8009FF94(s32 arg0) {
    SndSeq *p;
    SndSeq *base;

    base = D_800F5B80_sndSeqs;
    p = base;
    p += (arg0 & 0xFF);

    switch (p->nrpnState) {
    case 0:
        p->nrpnParam = 0;
        p->dataEntry = p->data2;
        break;
    case 1:
        p->nrpnParam = p->data2;
        break;
    case 2:
        p->nrpnParam = p->data2;
        break;
    }
    p->pos += 3;
}
