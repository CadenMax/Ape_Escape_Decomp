#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern u8 *D_8017EB94;

s32 Snd_ReadEvent_80131B7C(u8 arg0) {
    SndSeq *p;
    u8 c;

    p = D_8017EBB8;
    p = &p[arg0];
    c = D_8017EB94[p->pos];
    if (c & 0x80) {
        p->runStatus = c;
        p->status = D_8017EB94[p->pos];
    } else {
        p->pos = p->pos - 1;
        p->status = p->runStatus;
    }
    p->data1 = D_8017EB94[p->pos + 1];
    p->data2 = D_8017EB94[p->pos + 2];
    p->data3 = D_8017EB94[p->pos + 3];
    return 0;
}
