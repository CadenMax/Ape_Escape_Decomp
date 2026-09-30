#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern void Snd_SetKeyOffBit_8012418C(u8, u8);

u8 Snd_EvNoteOff_80123F90(s32 arg0) {
    SndSeq *p;
    SndVoice *e;
    s32 i;
    s32 id;
    u16 t;

    p = D_8016F3F8_sndSeqs;
    p += arg0 & 0xFF;
    for (i = 0; (u8)i < 0x18; i++) {
        e = &D_8016E370_sndVoices[(u8)i];
        id = arg0 & 0xFF;
        t = e->active;
        if (t == 1 && e->isSE == 0 && e->seq == id && e->bank == p->bank &&
            e->midiCh == (p->status & 0xF) && e->note == p->data1) {
            if (e->sustain != 0) {
                if (e->damperHeld != 0) {
                    e->damperHeld = 0;
                } else {
                    e->released = t;
                }
            } else {
                e->released = t;
                e->damperHeld = 0;
            }
            Snd_SetKeyOffBit_8012418C(arg0, i);
        }
    }
    p->pos += 3;
    return arg0;
}
