#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern u32 D_8017EB94_sndSeqData;
extern SndChannel *D_8018070C_sndChannel;

void Snd_CtlVibratoRate_801305FC(u8 seq) {
    SndSeq *p;
    SndVoice *q;
    u8 *ev;
    u8 val;
    u8 i;

    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    val = 240 / (60 - ((u8 *)(p->pos + D_8017EB94_sndSeqData))[2] * 58 / 127);

    if (p->sePlaying != 0) {
        for (i = 0; i < 0x18; i++) {
            q = &D_8017DB30_sndVoices[i];
            if (q->midiCh == (p->status & 0xF)) {
                ev = (u8 *)(p->pos + D_8017EB94_sndSeqData);
                if (q->tag == ev[3] && q->note == ev[4] && q->bank == p->bank && q->seq == seq && q->active == 1) {
                    q->vibRate = val;
                }
            }
        }

        p->pos += 5;
    } else {
        D_8018070C_sndChannel->vibRate = val;

        for (i = 0; i < 0x18; i++) {
            q = &D_8017DB30_sndVoices[i];
            if (q->midiCh == (p->status & 0xF) && q->bank == p->bank && q->seq == seq && q->active == 1) {
                q->vibRate = val;
            }
        }

        p->pos += 3;
    }
}
