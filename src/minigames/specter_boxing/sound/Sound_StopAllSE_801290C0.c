#include "ctx.h"
#include "sound.h"

extern s32 Snd_WaitTickIdle_80127024(void);
extern void Snd_SpinDelay_80123490(s32);
extern SndVoice D_8016E370_sndVoices[];
extern SpuRegs *D_8016F3F4_spuRegs;
extern SndSeq D_8016F3F8_sndSeqs[];

void Sound_StopAllSE_801290C0(s16 immediate) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    u8 i;

    if (Snd_WaitTickIdle_80127024() != 0) {
        return;
    }

    for (i = 0; i < 0x18; i++, p++) {
        if (D_8016E370_sndVoices[i].isSE != 0) {
            D_8016E370_sndVoices[i].released = 1;

            if (immediate != 0) {
                D_8016F3F4_spuRegs->voice[i].adsr1 = 0;
                D_8016F3F4_spuRegs->voice[i].adsr2 = 0;
            }

            if (i < 0x10) {
                D_8016F3F4_spuRegs->keyOffLo = 1 << i;
            } else {
                D_8016F3F4_spuRegs->keyOffHi = 1 << (i - 0x10);
            }

            Snd_SpinDelay_80123490(2);
        }

        if (p->seActive != 0) {
            p->wait = 0;
            p->seActive = 0;
            p->sePlaying = 0;
            p->volScaleR = 0;
            p->volScaleL = 0;
            p->seScaled = 0;
            p->seDone = 0;
        }
    }
}
