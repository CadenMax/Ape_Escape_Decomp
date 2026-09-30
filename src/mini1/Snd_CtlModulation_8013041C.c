#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern SndVoice D_8017DB30[];
extern u32 D_8017EB94;
extern u8 *D_8018070C;

void Snd_CtlModulation_8013041C(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    SndVoice *e2;
    u8 *q;
    s32 tmp;
    s32 tmp2;
    u8 i;

    p = D_8017EBB8;
    p = &p[arg0];
    i = 0;
    if (p->sePlaying != 0) {
        for (; i < 0x18; i++) {
            e = &D_8017DB30[i];
            if (e->isSE == 1) {
                q = (u8 *)(p->pos + D_8017EB94);
                if ((e->tag == q[3]) && (e->note == q[4]) && (e->bank == p->bank) &&
                    (e->seq == arg0) && (e->active == 1)) {
                    tmp = q[2];
                    e->vibOn = e->active;
                    e->vibDepth = tmp;
                }
            }
        }
        p->pos += 5;
    } else {
        D_8018070C[9] = ((u8 *)(p->pos + D_8017EB94))[2];
        for (; i < 0x18; i++) {
            e2 = &D_8017DB30[i];
            if ((e2->midiCh == (p->status & 0xF)) && (e2->bank == p->bank) &&
                (e2->seq == arg0) && (e2->active == 1)) {
                tmp2 = ((u8 *)(p->pos + D_8017EB94))[2];
                e2->vibOn = e2->active;
                e2->vibDepth = tmp2;
            }
        }
        p->pos += 3;
    }
}
