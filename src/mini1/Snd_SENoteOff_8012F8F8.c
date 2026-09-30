#include "ctx.h"
#include "sound.h"

extern SndVoice D_8017DB30_sndVoices[];
extern SndSeq D_8017EBB8_sndSeqs[];
extern void Snd_SetKeyOffBit_8012FCAC(s32, s32);

u8 Snd_SENoteOff_8012F8F8(u8 arg0) {
    SndSeq *b;
    SndVoice *a;
    u32 mask;
    u32 mask2;
    u8 i;

    mask = 0;
    mask2 = 0;
    b = D_8017EBB8_sndSeqs;
    b = &b[arg0];

    for (i = 0; i < 0x18; i++) {
        a = &D_8017DB30_sndVoices[i];
        if (a->active == 1 && a->isSE == 1 && a->bank == b->bank && a->tag == b->data3 && a->note == b->data1 && a->sustain == 1) {
            if (a->seq == arg0) {
                mask |= 1 << i;
            } else {
                mask2 |= 1 << i;
            }
        }
    }

    i = 0;
    if (mask == 0) {
        mask = mask2;
    }

    for (; i < 0x18; i++) {
        if (mask & (1 << i)) {
            Snd_SetKeyOffBit_8012FCAC(arg0, i);
            D_8017DB30_sndVoices[i].released = 1;
        }
    }

    b->pos += 4;
    return i;
}
