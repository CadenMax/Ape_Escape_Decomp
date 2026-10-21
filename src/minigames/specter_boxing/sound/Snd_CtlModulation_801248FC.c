#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern u32 D_8016F3D4_sndSeqData;
extern SndChannel *D_80170F4C_sndChannel;

void Snd_CtlModulation_801248FC(u8 seq) {
    SndSeq *p;
    SndVoice *e;
    SndVoice *e2;
    u8 *q;
    s32 tmp;
    s32 tmp2;
    u8 i;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    i = 0;

    if (p->sePlaying != 0) {
        for (; i < 0x18; i++) {
            e = &D_8016E370_sndVoices[i];
            if (e->isSE == 1) {
                q = (u8 *)(p->pos + D_8016F3D4_sndSeqData);
                if ((e->tag == q[3]) && (e->note == q[4]) && (e->bank == p->bank) &&
                    (e->seq == seq) && (e->active == 1)) {
                    tmp = q[2];
                    e->vibOn = e->active;
                    e->vibDepth = tmp;
                }
            }
        }

        p->pos += 5;
    } else {
        D_80170F4C_sndChannel->modulation = ((u8 *)(p->pos + D_8016F3D4_sndSeqData))[2];

        for (; i < 0x18; i++) {
            e2 = &D_8016E370_sndVoices[i];
            if ((e2->midiCh == (p->status & 0xF)) && (e2->bank == p->bank) &&
                (e2->seq == seq) && (e2->active == 1)) {
                tmp2 = ((u8 *)(p->pos + D_8016F3D4_sndSeqData))[2];
                e2->vibOn = e2->active;
                e2->vibDepth = tmp2;
            }
        }

        p->pos += 3;
    }
}
