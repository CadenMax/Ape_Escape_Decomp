#include "ctx.h"
#include "sound.h"

extern SndVoice D_800E08B0_sndVoices[];
extern SndSeq D_800F5B80_sndSeqs[];

extern void Snd_SetKeyOffBit_8009E5B8(u8, u8);

u8 Snd_EvNoteOff_8009E3BC(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    u16 i;

    p = D_800F5B80_sndSeqs;
    p = &p[arg0];
    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0_sndVoices[i];
        if (e->active == 1 && e->isSE == 0 && e->seq == arg0 && e->bank == p->bank &&
            e->midiCh == (p->status & 0xF) && e->note == p->data1) {
            if (e->sustain != 0) {
                if (e->damperHeld != 0) {
                    e->damperHeld = 0;
                } else {
                    e->released = e->active;
                }
            } else {
                e->released = e->active;
                e->damperHeld = 0;
            }
            Snd_SetKeyOffBit_8009E5B8(arg0, (u8) i);
        }
    }
    p->pos += 3;
    return arg0;
}
