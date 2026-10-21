#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];

void Snd_CtlNrpnLsb_80125B4C(u8 seq) {
    SndSeq *p;
    s32 mode;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    mode = p->nrpnState;
    switch (mode) {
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

    p->pos = p->pos + 3;
}
