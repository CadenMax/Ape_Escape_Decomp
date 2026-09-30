#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];

void Snd_CtlNrpnMsb_80125BD0(u8 arg0) {
    SndSeq *p;
    u32 temp;
    u32 cnt;

    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    switch (p->data2) {
    case 0x14:
        p->nrpnState = 0;
        p->nrpnParam = 0;
        p->loopStatus = p->status;
        p->loopPos = p->pos;
        break;
    case 0x1E:
        temp = p->dataEntry;
        if (temp != 0x7F) {
            cnt = p->loopCount;
            if (cnt >= temp) {
                p->loopPos = 0;
                p->loopJump = 0;
                p->loopCount = 0;
            } else {
                p->loopCount = cnt + 1;
                p->loopJump = 1;
            }
        } else {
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
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        p->nrpnState = 2;
        p->nrpnTone = p->data2;
        break;
    }
    p->pos += 3;
}
