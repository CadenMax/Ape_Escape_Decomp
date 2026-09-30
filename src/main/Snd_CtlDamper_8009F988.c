#include "ctx.h"
#include "sound.h"

typedef struct Unk80170F4C {
    u8 pad0[0xB];
    u8 unkB;
} Unk80170F4C;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern s32 D_800E1914_sndSeqData;
extern Unk80170F4C *D_800B4EA0_sndChannel;

extern void Snd_SetKeyOffBit_8009E5B8(s32, s32);

void Snd_CtlDamper_8009F988(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    u32 i;
    u32 j;

    p = D_800F5B80_sndSeqs;
    p += arg0;
    D_800B4EA0_sndChannel->unkB = *(u8 *)(p->pos + D_800E1914_sndSeqData + 2);
    if (*(u8 *)(p->pos + D_800E1914_sndSeqData + 2) == 0) {
        for (i = 0; (i & 0xFFFF) < 0x18; i++) {
            j = i & 0xFFFF;
            e = &D_800E08B0_sndVoices[j];
            if (e->midiCh == (p->status & 0xF) && e->bank == p->bank &&
                e->seq == arg0 && e->sustain != 0) {
                if (D_800B4EA0_sndChannel->unkB == 0) {
                    Snd_SetKeyOffBit_8009E5B8(arg0, (u8)i);
                    e->released = 1;
                } else {
                    e->damperHeld = 1;
                }
            }
        }
    }
    p->pos += 3;
}
