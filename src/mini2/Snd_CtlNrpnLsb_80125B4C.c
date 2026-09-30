#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];

void Snd_CtlNrpnLsb_80125B4C(u8 arg0) {
    SndSeq *p;
    s32 mode;

    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    mode = p->nrpnState;
    if (mode == 1) {
        goto case12;
    }
    if (mode < 2) {
        if (mode == 0) {
            goto case0;
        }
        goto end;
    }
    if (mode == 2) {
        goto case12;
    }
    goto end;
case0:
    p->nrpnParam = 0;
    p->dataEntry = p->data2;
    goto end;
case12:
    p->nrpnParam = p->data2;
end:
    p->pos = p->pos + 3;
}
