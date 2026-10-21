#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];

void Snd_CtlNrpnMsb_800A0018(u8 seq) {
    SndSeq *p;
    u8 loops;

    p = D_800F5B80_sndSeqs;
    p += seq;
    switch (p->data2) {
    case 0x14:
        p->nrpnState = 0;
        p->nrpnParam = 0;
        p->loopStatus = p->status;
        p->loopPos = p->pos;
        break;
    case 0x1E:
        loops = p->dataEntry;
        if (loops == 0x7F) {
            p->loopJump = 1;
        } else if (p->loopCount >= loops) {
            p->loopPos = 0;
            p->loopJump = 0;
            p->loopCount = 0;
        } else {
            p->loopCount = p->loopCount + 1;
            p->loopJump = 1;
        }

        p->nrpnState = 0;
        break;
    case 0x10:
        p->nrpnState = 1;
        break;
    case 0x7F:
        p->nrpnState = 2;
        p->nrpnTone = 0xFF;
        break;
    case 0 ... 0xF:
        p->nrpnState = 2;
        p->nrpnTone = p->data2;
        break;
    }

    p->pos = p->pos + 3;
}
