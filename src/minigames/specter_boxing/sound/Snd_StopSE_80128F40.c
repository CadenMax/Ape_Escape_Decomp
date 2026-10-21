#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern SpuRegs *D_8016F3F4_spuRegs;

extern s32 Snd_WaitTickIdle_80127024(void);
extern void Snd_SpinDelay_80123490(s32);

void Snd_StopSE_80128F40(s16 slot) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    SndVoice *e;
    u8 i;

    if (Snd_WaitTickIdle_80127024() != 0) {
        return;
    }

    if ((slot & 0x7FFF) >= 0x18) {
        return;
    }

    if (slot >= 0x18) {
        return;
    }

    p += slot & 0x7FFF;
    if (p->seActive != 0) {
        p->wait = 0;
        p->sePlaying = 0;
        p->seActive = 0;
        p->seDone = 0;
        p->seLoop = 0;
        p->loopCount = 0;
        p->loopJump = 0;
    }

    for (i = 0; i < 0x18; i++) {
        e = &D_8016E370_sndVoices[i];
        if (e->isSE != 0 && (e->seq == slot || e->seq == (slot & 0x7FFF))) {
            if (slot & 0x8000) {
                D_8016F3F4_spuRegs->voice[i].adsr1 = 0;
                D_8016F3F4_spuRegs->voice[i].adsr2 = 0;
                e->active = 0;
            }

            e->released = 1;

            if (i < 0x10) {
                D_8016F3F4_spuRegs->keyOffLo = 1 << i;
            } else {
                D_8016F3F4_spuRegs->keyOffHi = 1 << (i - 0x10);
            }

            Snd_SpinDelay_80123490(2);
        }
    }
}
