#include "ctx.h"
#include "sound.h"

extern SndVoice D_8017DB30_sndVoices[];
extern SndSeq D_8017EBB8_sndSeqs[];
extern void Snd_SetKeyOffBit_8012FCAC(s32, s32);

u8 Snd_EvNoteOff_8012FAB0(u8 arg0) {
    SndSeq *b;
    SndVoice *a;
    u8 i;

    b = D_8017EBB8_sndSeqs;
    b = &b[arg0];
    for (i = 0; i < 0x18; i++) {
        a = &D_8017DB30_sndVoices[i];
        if (a->active == 1 && a->isSE == 0 && a->seq == arg0 &&
            a->bank == b->bank && a->midiCh == (b->status & 0xF) &&
            a->note == b->data1) {
            if (a->sustain != 0) {
                if (a->damperHeld == 0) {
                    a->released = a->active;
                } else {
                    a->damperHeld = 0;
                }
            } else {
                a->released = a->active;
                a->damperHeld = 0;
            }
            Snd_SetKeyOffBit_8012FCAC(arg0, i);
        }
    }
    b->pos += 3;
    return arg0;
}
