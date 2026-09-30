#include "ctx.h"
#include "sound.h"

typedef struct Struct80170F4C {
    u8 pad0[0xC];
    u8 unkC;
} Struct80170F4C;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern Struct80170F4C *D_800B4EA0_sndChannel;
extern u32 D_800E1914_sndSeqData;

void Snd_CtlVibratoRate_8009EF08(u8 seq) {
    SndSeq *p;
    SndVoice *e;
    u8 *q;
    u16 rate;
    u16 i;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    rate = 240 / (60 - ((((u8 *)(p->pos + D_800E1914_sndSeqData))[2] * 58) / 127));
    if (p->sePlaying != 0) {
        for (i = 0; i < 0x18; i++) {
            e = &D_800E08B0_sndVoices[i];
            if (e->midiCh == (p->status & 0xF)) {
                q = (u8 *)(p->pos + D_800E1914_sndSeqData);
                if ((e->tag == q[3]) && (e->note == q[4]) && (e->bank == p->bank) &&
                    (e->seq == seq) && (e->active == 1)) {
                    e->vibRate = rate;
                }
            }
        }
        p->pos += 5;
    } else {
        D_800B4EA0_sndChannel->unkC = rate;
        for (i = 0; i < 0x18; i++) {
            e = &D_800E08B0_sndVoices[i];
            if ((e->midiCh == (p->status & 0xF)) && (e->bank == p->bank) &&
                (e->seq == seq) && (e->active == 1)) {
                e->vibRate = rate;
            }
        }
        p->pos += 3;
    }
}
