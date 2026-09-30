#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern u8 *D_8017EB94_sndSeqData;

void Snd_CtlSELoop_801311D8(s32 arg0) {
    SndSeq *p;
    u8 *data;
    s32 off;
    u8 c;

    p = D_8017EBB8_sndSeqs;
    p = &p[arg0 & 0xFF];
    p->loopJump = 1;
    p->seLoop = 1;
    off = p->pos;
    data = D_8017EB94_sndSeqData;
    c = data[off + 4];
    if (c != 0) {
        if (p->loopCount == c) {
            p->loopJump = 0;
            p->loopCount = 0;
            p->seLoop = 0;
        } else {
            p->loopPos = (data[off + 3] << 8) + data[off + 2];
            p->loopStatus = data[p->loopPos];
            p->loopCount = p->loopCount + 1;
        }
    } else {
        p->loopPos = data[off + 3] << 8;
        p->loopPos |= data[p->pos + 2];
        p->loopStatus = data[p->loopPos];
    }
    p->pos = p->pos + 5;
}
