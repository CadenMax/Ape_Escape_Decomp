#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];

void Snd_CtlNrpnLsb_8013166C(u8 arg0) {
    SndSeq *p;
    u8 t;

    p = D_8017EBB8_sndSeqs;
    p = &p[arg0];
    t = p->nrpnState;
    switch (t) {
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
