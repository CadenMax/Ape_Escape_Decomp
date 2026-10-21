#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern s32 D_8016F3D4_sndSeqData;
extern SndChannel *D_80170F4C_sndChannel;

extern void Snd_SetKeyOffBit_8012418C(s32, s32);

void Snd_CtlDamper_80125544(u8 seq) {
    SndSeq *p;
    SndVoice *e;
    u32 i;
    u32 j;

    p = D_8016F3F8_sndSeqs;
    p += seq;
    D_80170F4C_sndChannel->damper = *(u8 *)(p->pos + D_8016F3D4_sndSeqData + 2);

    if (*(u8 *)(p->pos + D_8016F3D4_sndSeqData + 2) == 0) {
        for (i = 0; (i & 0xFF) < 0x18; i++) {
            j = i & 0xFF;
            e = &D_8016E370_sndVoices[j];
            if (e->midiCh == (p->status & 0xF) && e->bank == p->bank &&
                e->seq == seq && e->sustain != 0) {
                if (D_80170F4C_sndChannel->damper == 0) {
                    Snd_SetKeyOffBit_8012418C(seq, j);
                    e->released = 1;
                } else {
                    e->damperHeld = 1;
                }
            }
        }
    }

    p->pos += 3;
}
