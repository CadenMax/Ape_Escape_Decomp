#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8[];
extern SndVoice D_8017DB30[];
extern u32 D_8017EB94;
extern u8 *D_8018070C;

void Snd_CtlVibratoRate_801305FC(u8 arg0) {
    SndSeq *p;
    SndVoice *q;
    u8 *seq;
    u8 val;
    u8 i;

    p = D_8017EBB8;
    p = &p[arg0];
    val = 240 / (60 - ((u8 *)(p->pos + D_8017EB94))[2] * 58 / 127);
    if (p->sePlaying != 0) {
        for (i = 0; i < 0x18; i++) {
            q = &D_8017DB30[i];
            if (q->midiCh == (p->status & 0xF)) {
                seq = (u8 *)(p->pos + D_8017EB94);
                if (q->tag == seq[3] && q->note == seq[4] && q->bank == p->bank && q->seq == arg0 && q->active == 1) {
                    q->vibRate = val;
                }
            }
        }
        p->pos += 5;
    } else {
        D_8018070C[0xC] = val;
        for (i = 0; i < 0x18; i++) {
            q = &D_8017DB30[i];
            if (q->midiCh == (p->status & 0xF) && q->bank == p->bank && q->seq == arg0 && q->active == 1) {
                q->vibRate = val;
            }
        }
        p->pos += 3;
    }
}
