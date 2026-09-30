#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern u8 *D_800E1914_sndSeqData;

s32 Snd_ReadEvent_800A049C(u8 arg0) {
    SndSeq *p;
    u8 c;

    p = D_800F5B80_sndSeqs;
    p = &p[arg0];
    c = D_800E1914_sndSeqData[p->pos];
    if (c & 0x80) {
        p->runStatus = c;
        p->status = D_800E1914_sndSeqData[p->pos];
    } else {
        p->pos = p->pos - 1;
        p->status = p->runStatus;
    }
    *((u8 *)p + 2) = D_800E1914_sndSeqData[p->pos + 1];
    *((u8 *)p + 3) = D_800E1914_sndSeqData[p->pos + 2];
    *((u8 *)p + 5) = D_800E1914_sndSeqData[p->pos + 3];
    return 0;
}
