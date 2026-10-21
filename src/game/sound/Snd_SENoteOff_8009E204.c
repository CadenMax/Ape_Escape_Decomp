#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern void Snd_SetKeyOffBit_8009E5B8(u8, u8);

u8 Snd_SENoteOff_8009E204(u8 seq) {
    SndSeq *p;
    SndVoice *e;
    u32 selfMask;
    u32 otherMask;
    u16 i;

    selfMask = 0;
    otherMask = 0;
    p = D_800F5B80_sndSeqs;
    p = &p[seq];

    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0_sndVoices[i];
        if (e->active == 1 && e->isSE == 1 && e->bank == p->bank &&
            e->tag == p->data3 && e->note == p->data1 && e->sustain == 1) {
            if (e->seq == seq) {
                selfMask |= 1 << i;
            } else {
                otherMask |= 1 << i;
            }
        }
    }

    i = 0;

    if (selfMask == 0) {
        selfMask = otherMask;
    }

    for (; i < 0x18; i++) {
        if (selfMask & (1 << i)) {
            Snd_SetKeyOffBit_8009E5B8(seq, (u8) i);
            D_800E08B0_sndVoices[i].released = 1;
        }
    }

    p->pos += 4;
    return (u8) i;
}
