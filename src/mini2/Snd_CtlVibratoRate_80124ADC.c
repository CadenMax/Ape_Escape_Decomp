#include "ctx.h"
#include "sound.h"

typedef struct Struct80170F4C {
    u8 pad0[0xC];
    u8 unkC;
} Struct80170F4C;

extern SndSeq D_8016F3F8[];
extern SndVoice D_8016E370[];
extern Struct80170F4C *D_80170F4C;
extern u32 D_8016F3D4;

void Snd_CtlVibratoRate_80124ADC(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    u8 *q;
    u8 val;
    u8 i;

    p = D_8016F3F8;
    p = &p[arg0];
    val = 240 / (60 - ((((u8 *)(p->pos + D_8016F3D4))[2] * 58) / 127));
    if (p->sePlaying != 0) {
        for (i = 0; i < 0x18; i++) {
            e = &D_8016E370[i];
            if (e->midiCh == (p->status & 0xF)) {
                q = (u8 *)(p->pos + D_8016F3D4);
                if ((e->tag == q[3]) && (e->note == q[4]) && (e->bank == p->bank) &&
                    (e->seq == arg0) && (e->active == 1)) {
                    e->vibRate = val;
                }
            }
        }
        p->pos += 5;
    } else {
        D_80170F4C->unkC = val;
        for (i = 0; i < 0x18; i++) {
            e = &D_8016E370[i];
            if ((e->midiCh == (p->status & 0xF)) && (e->bank == p->bank) &&
                (e->seq == arg0) && (e->active == 1)) {
                e->vibRate = val;
            }
        }
        p->pos += 3;
    }
}
