#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 value;                           // controller value (event byte 2)
    u8 tag;                             // SE form: voice tag (event byte 3)
    u8 note;                            // SE form: note (event byte 4)
} UnkAnim;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern u32 D_800E1914_sndSeqData;
extern SndChannel *D_800B4EA0_sndChannel;

void Snd_CtlModulation_8009ED28(u8 seq) {
    SndSeq *p;
    SndVoice *q;
    SndVoice *q2;
    UnkAnim *r;
    u16 i;
    s16 depth;
    s16 depth2;

    p = D_800F5B80_sndSeqs;
    p += seq;
    i = 0;

    if (p->sePlaying != 0) {
        do {
            q = &D_800E08B0_sndVoices[i];
            if (q->isSE == 1) {
                r = (UnkAnim *)(p->pos + D_800E1914_sndSeqData);
                if (q->tag == r->tag && q->note == r->note &&
                    q->bank == p->bank && q->seq == seq && q->active == 1) {
                    depth = r->value;
                    q->vibOn = q->active;
                    q->vibDepth = depth;
                }
            }

            i++;
        } while (i < 0x18);

        p->pos += 5;
    } else {
        D_800B4EA0_sndChannel->modulation = ((UnkAnim *)(p->pos + D_800E1914_sndSeqData))->value;

        do {
            q2 = &D_800E08B0_sndVoices[i];
            if (q2->midiCh == (p->status & 0xF) && q2->bank == p->bank &&
                q2->seq == seq && q2->active == 1) {
                depth2 = ((UnkAnim *)(p->pos + D_800E1914_sndSeqData))->value;
                q2->vibOn = q2->active;
                q2->vibDepth = depth2;
            }

            i++;
        } while (i < 0x18);

        p->pos += 3;
    }
}
